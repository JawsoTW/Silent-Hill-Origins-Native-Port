// rwa 0xA8EC SpuUpdate(SpuDevice *d): sends this frame's changes to the SPU2. Master volume (core 1), effect volume, effect
// settings and output mode are sent when they differ from what was sent last. Then the voice mix switches of each core
// (VMIXL/VMIXR/VMIXEL/VMIXER: the masked voices take the new bits, the rest keep the SPU2's) and the key-offs.
// Voices keyed off and not keyed on get their loop address parked at 0x5000 (after a 6 ms wait when some voice is
// both). Keyed-on voices are set up (0xBEB4) and keyed on, every voice not in state 3 reads its position (0xBE28;
// state 2 becomes 4), the frame callback (if any) gets the device, and after 284 us the keyed-on voices get their
// loop address back (0x5010 when the voice has no loop).
#include "rwa.h"
using namespace rwa;

static constexpr uint32_t SpuSetMasterVolume = 0xAE70, SpuSetEffectVolume = 0xB45C, SpuSetEffect = 0xB1F4,
                          SpuSetOutputMode = 0xB4F4, SpuSetKeys = 0xA7CC, VoiceKeyOn = 0xBEB4,
                          VoiceGetPosition = 0xBE28, OutputTransfer = 0x10EA0;

IOP_DECOMP(rwa, 0xA8EC, SpuUpdate)
{
    const uint32_t d = arg(c, 0);
    const uint32_t f = frame(c, 0x58);
    const uint32_t keyOn0 = ld32(c, d + spu::keyOn), keyOn1 = ld32(c, d + spu::keyOn + 4);
    const uint32_t keyOff0 = ld32(c, d + spu::keyOff), keyOff1 = ld32(c, d + spu::keyOff + 4);
    auto voice = [&](uint32_t i) { return d + i * spu::voiceSize; };
    auto state = [&](uint32_t i) { return mod(c, g_voices) + i * kVoiceSize; };

    if (ld32(c, d + spu::masterVolumeSent) != ld32(c, d + spu::masterVolume))
        call(c, mod(c, SpuSetMasterVolume), d, ld32(c, d + spu::masterVolume));
    if (lds16(c, d + spu::effectVolumeSent) != lds16(c, d + spu::effectVolume) ||
        lds16(c, d + spu::effectVolumeSent + 2) != lds16(c, d + spu::effectVolume + 2))
        call(c, mod(c, SpuSetEffectVolume), d, lds16(c, d + spu::effectVolume), lds16(c, d + spu::effectVolume + 2));
    if (ld32(c, d + spu::effectSent) != ld32(c, d + spu::effect) ||
        ld32(c, d + spu::effectDelaySent) != ld32(c, d + spu::effectDelay) ||
        ld32(c, d + spu::effectFeedbackSent) != ld32(c, d + spu::effectFeedback))
    {
        st32(c, d + spu::effectDelaySent, ld32(c, d + spu::effectDelay));
        st32(c, d + spu::effectFeedbackSent, ld32(c, d + spu::effectFeedback));
        call(c, mod(c, SpuSetEffect), d, ld32(c, d + spu::effect));
    }
    if (ld32(c, d + spu::outputModeSent) != ld32(c, d + spu::outputMode))
        call(c, mod(c, SpuSetOutputMode), d, ld32(c, d + spu::outputMode));

    // mix switches: {offset in the mix block, switch register, CpuSuspendIntr state slot}
    static constexpr uint32_t kMix[4][3] = {{0x0, 0x1800, 0x54}, {0x8, 0x1A00, 0x50}, {0x10, 0x1900, 0x4C},
                                            {0x18, 0x1B00, 0x48}};
    for (uint32_t core = 0; core < 2; ++core)
    {
        const uint32_t mask = ld32(c, d + spu::mixMask + 4 * core);
        for (const auto &m : kMix)
        {
            const uint32_t want = d + spu::mix + m[0] + 4 * core, sent = d + spu::mixSent + m[0] + 4 * core;
            if (ld32(c, sent) == ld32(c, want))
                continue;
            st32(c, sent, ld32(c, want));
            call(c, mod(c, stub::CpuSuspendIntr), f + m[2]);
            const uint32_t reg = (core | m[1]) & 0xFFFF;
            const uint32_t now = call(c, mod(c, stub::sceSdGetSwitch), reg);
            call(c, mod(c, stub::sceSdSetSwitch), reg, ld32(c, want) | (~mask & now));
            call(c, mod(c, stub::CpuResumeIntr), ld32(c, f + m[2]));
        }
    }
    st32(c, d + spu::mixMaskSent, ld32(c, d + spu::mixMask));
    st32(c, d + spu::mixMaskSent + 4, ld32(c, d + spu::mixMask + 4));
    call(c, mod(c, SpuSetKeys), 0x1600, d + spu::keyOff, d + spu::keyOff + 4);

    if ((keyOff0 & keyOn0) != 0 || (keyOff1 & keyOn1) != 0)
        call(c, mod(c, stub::DelayThread), 6000);
    for (uint32_t i = 0; i < 24; ++i)
    {
        const uint32_t bit = 1u << i;
        if ((keyOff0 & bit) != 0 && (keyOn0 & bit) == 0)
        {
            st32(c, voice(i) + spu::vLoop, 0x5000);
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2140) & 0xFFFF, 0x5000);
        }
        if ((keyOff1 & bit) != 0 && (keyOn1 & bit) == 0)
        {
            st32(c, voice(i + 24) + spu::vLoop, 0x5000);
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2141) & 0xFFFF, 0x5000);
        }
    }
    if (keyOn0 != 0)
        for (uint32_t i = 0; i < 24; ++i)
            if ((keyOn0 & (1u << i)) != 0)
                call(c, mod(c, VoiceKeyOn), state(i));
    if (keyOn1 != 0)
        for (uint32_t i = 0; i < 24; ++i)
            if ((keyOn1 & (1u << i)) != 0)
                call(c, mod(c, VoiceKeyOn), state(i + 24));
    call(c, mod(c, SpuSetKeys), 0x1500, d + spu::keyOn, d + spu::keyOn + 4);

    for (uint32_t i = 0; i < ld32(c, d + spu::voiceCount); ++i)
    {
        const uint32_t v = voice(i);
        if (ld32(c, v + spu::vState) == 3)
            continue;
        st32(c, v + spu::vPosition, call(c, mod(c, VoiceGetPosition), state(i)));
        if (ld32(c, v + spu::vState) == 2)
            st32(c, v + spu::vState, 4);
    }
    if (ld32(c, d + spu::frameCallback) != 0)
        call(c, mod(c, OutputTransfer), ld32(c, d + spu::frameCallback), d, 0x680, 0x14, 0, 0, 0, 0);
    call(c, mod(c, stub::DelayThread), 0x11C);
    auto loopAddress = [&](uint32_t v) {
        return (ld32(c, v + spu::vFlags) & 1) != 0 ? ld32(c, v + spu::vLoop) : 0x5010u;
    };
    for (uint32_t i = 0; i < 24; ++i)
    {
        const uint32_t bit = 1u << i;
        if ((keyOn0 & bit) != 0)
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2140) & 0xFFFF, loopAddress(voice(i)));
        if ((keyOn1 & bit) != 0)
            call(c, mod(c, stub::sceSdSetAddr), (i << 1 | 0x2141) & 0xFFFF, loopAddress(voice(i + 24)));
    }
}
