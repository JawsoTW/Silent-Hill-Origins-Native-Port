// rwa 0xBFB4 VoiceUpdateVolume(Voice *v): the voice thread's per-voice volume step, for left then right:
// 1. A side whose inversion changed starts over from target 0. A side still sweeping (flag 8 left / 0x10 right)
//    reads the SPU2's current volume (VOLXL/VOLXR; a negative reading is negated, -0x8000 read as 0x7FFF) and,
//    when the voice's phase disagrees with the reading, writes it back halved. While the target is more than 0x180
//    away from what the SPU2 reached, that reached value counts as sent; within 0x180 the target is sent as a fixed
//    volume (halved, inverted as the slot says) and the sweep ends.
// 2. When the target moved by 128 or more since the last send, a sweep toward it is started instead (rate from
//    the table at 0x1E284, by the distance / 128: 0xA000 | rate + 1 down, 0x8000 | rate up, 0x1000 inverted) and
//    flagged; otherwise an inversion change resends the fixed volume.
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t s_sweepRates = 0x1E284; // indexed from 1 (the word at index 0 is g_voiceSema)

IOP_DECOMP(rwa, 0xBFB4, VoiceUpdateVolume)
{
    const uint32_t v = arg(c, 0);
    frame(c, 0x20);
    const uint32_t slot = ld32(c, v + voice::slot);
    const uint32_t flags = v + voice::flags;
    struct Side
    {
        uint32_t invert, sweeping, target, sent, volumeParam, currentParam;
    };
    static constexpr Side kLeft = {4, 8, voice::volumeL, voice::volumeLSent, 0x000, 0x600};
    static constexpr Side kRight = {2, 0x10, voice::volumeR, voice::volumeRSent, 0x100, 0x700};
    auto reg = [&](const Side &s) { return (ld32(c, v + voice::sdVoice) | s.volumeParam) & 0xFFFF; };
    auto setFlag = [&](uint32_t bit, bool on) { st32(c, flags, on ? ld32(c, flags) | bit : ld32(c, flags) & ~bit); };

    // sends the target as a fixed volume and notes it as sent
    auto sendFixed = [&](const Side &s) {
        uint32_t volume = ld32(c, v + s.target);
        const bool inverted = (ld32(c, ld32(c, v + voice::slot) + voice::sFlags) & s.invert) != 0;
        if (inverted)
            volume = 0u - volume;
        setFlag(s.invert, inverted);
        call(c, mod(c, stub::sceSdSetParam), reg(s), static_cast<uint32_t>(static_cast<int32_t>(volume) >> 1) & 0x7FFF);
        st32(c, v + s.sent, ld32(c, v + s.target));
        setFlag(s.sweeping, false);
    };

    static constexpr const Side *kSides[2] = {&kLeft, &kRight};
    for (const Side *s : kSides)
        if ((ld32(c, flags) & s->invert) != (ld32(c, slot + voice::sFlags) & s->invert))
            st32(c, v + s->target, 0);

    auto settle = [&](const Side &s) {
        if ((ld32(c, flags) & s.sweeping) == 0)
            return;
        const uint32_t current = (ld32(c, v + voice::sdVoice) | s.currentParam) & 0xFFFF;
        int16_t reached = static_cast<int16_t>(call(c, mod(c, stub::sceSdGetParam), current));
        if ((reached & 0x8000) != 0)
        {
            reached = static_cast<int16_t>(reached == -0x8000 ? 0x7FFF : -reached);
            if ((ld32(c, flags) & s.invert) == 0)
                call(c, mod(c, stub::sceSdSetParam), reg(s), static_cast<uint32_t>(reached >> 1) & 0xFFFF);
        }
        else if ((ld32(c, flags) & s.invert) != 0)
            call(c, mod(c, stub::sceSdSetParam), reg(s), static_cast<uint32_t>(-reached >> 1) & 0x7FFF);
        const int32_t diff = static_cast<int32_t>(ld32(c, v + s.target)) - reached;
        if (diff > 0x180 || diff < -0x180) // still far from the target: what was reached counts as sent
            st32(c, v + s.sent, static_cast<uint32_t>(static_cast<int32_t>(reached)));
        else
            sendFixed(s);
    };
    settle(kLeft);
    settle(kRight);

    const int32_t stepL = static_cast<int32_t>(ld32(c, v + voice::volumeL) - ld32(c, v + voice::volumeLSent)) >> 7;
    const int32_t stepR = static_cast<int32_t>(ld32(c, v + voice::volumeR) - ld32(c, v + voice::volumeRSent)) >> 7;
    auto sweep = [&](const Side &s, int32_t step) {
        if (step != 0)
        {
            uint32_t mode = step < 0 ? (ld32(c, mod(c, s_sweepRates) + 4u * static_cast<uint32_t>(-step)) + 1) | 0xA000
                                     : ld32(c, mod(c, s_sweepRates) + 4u * static_cast<uint32_t>(step)) | 0x8000;
            mode &= 0xFFFF;
            if ((ld32(c, flags) & s.invert) != 0)
                mode = (mode | 0x1000) & 0xFFFF;
            call(c, mod(c, stub::sceSdSetParam), reg(s), mode);
            setFlag(s.sweeping, true);
            return;
        }
        if ((ld32(c, flags) & s.invert) != (ld32(c, slot + voice::sFlags) & s.invert))
            sendFixed(s);
    };
    sweep(kLeft, stepL);
    sweep(kRight, stepR);
}
