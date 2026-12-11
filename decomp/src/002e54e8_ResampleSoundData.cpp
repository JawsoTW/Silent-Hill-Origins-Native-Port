// 0x2E54E8 ResampleSoundData(from, data, offset, to, out, outStart): converts sound data at data + offset from from's
// rate to to's. *outStart (or a word of the frame when none is given) gets where the piece starts in to's terms
// (ConvertedSoundSize 0x2E4EC8(from, offset, to)), and the whole converted size is worked out as that function does.
// Without out only the size is returned (that size - *outStart). With equal rates the data is copied (0x1D7F70) the
// whole converted size. Else (total - start) / sample bytes samples, whole frames of to's channels (+0xD) when there
// are two or more, are made by stepping through the input at from rate / to rate per frame: each output sample is
// the current input sample * the fraction + the previous output frame's input sample * (1 - fraction), stored as
// to's sample type (+0xC 8 or 16 bits, unsigned when bit 0 of +0x18 is set). When the position passes 1 it drops by
// 1 (while above 1) and the input moves on one frame each time. Returns the converted size, and leaves f0 as the
// game does.
// 0xD0-byte frame: the previous samples +0 (floats, one per channel), the current ones +0x18, the start +0x30,
// ra +0x40, s7..s0 +0x50..+0xC0. Many channels would run over the frame, in the game's order here too.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E54E8, ResampleSoundData, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 7);
    const uint32_t data = reg(ctx, 5) + reg(ctx, 6); // s4
    uint32_t out = reg(ctx, 8);                        // s3
    Frame f(ctx, 0xD0);
    const uint32_t sp = f.at(0);
    const uint32_t startAt = reg(ctx, 9) != 0 ? reg(ctx, 9) : sp + 0x30u; // s5
    uint64_t saved[16]; // s0-s7
    std::memcpy(saved, &ctx->r[16], 16 * sizeof(uint64_t));
    const int slotOf[8] = {0xC0, 0xB0, 0xA0, 0x90, 0x80, 0x70, 0x60, 0x50}; // s0..s7
    for (int i = 0; i < 8; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x40u, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 16 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const auto unsignedToFloat = [](uint32_t x) {
        if (static_cast<int32_t>(x) >= 0)
            return cvtsw(static_cast<int32_t>(x));
        const float half = cvtsw(static_cast<int32_t>((x >> 1) | (x & 1u)));
        return add_s(half, half);
    };

    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x2E4EC8u);
    g.st32(startAt, reg(ctx, 2));
    // the whole converted size, as 0x2E4EC8 works it out
    const uint32_t sampleBytes = g.ld8(to + 0xCu) >> 3;
    const float whole = unsignedToFloat(g.ld32(from + 8u));
    const uint32_t channels = g.ld8(to + 0xDu); // t8, s7
    const float bits = div_s(cvtsw(static_cast<int32_t>(g.ld8(to + 0xCu))), cvtsw(static_cast<int32_t>(g.ld8(from + 0xCu))));
    const float channelRatio = div_s(cvtsw(static_cast<int32_t>(channels)), cvtsw(static_cast<int32_t>(g.ld8(from + 0xDu))));
    const uint32_t toRate = g.ld32(to), fromRate = g.ld32(from);
    const float format = mul_s(bits, channelRatio);
    const float rate = div_s(unsignedToFloat(toRate), unsignedToFloat(fromRate));
    const int32_t converted = cvtws(mul_s(whole, mul_s(format, rate)));
    const uint32_t rounded = (static_cast<uint32_t>(converted) - 1u + sampleBytes) & (0u - sampleBytes);
    float f0 = unsignedToFloat(rounded);
    const uint32_t start = g.ld32(startAt);
    const uint32_t total = static_cast<uint32_t>(cvtws(f0)); // s6
    if (out != 0)
        out += start;
    // the sample type: 1 / 2 = unsigned / signed bytes, 3 / 4 = unsigned / signed halfwords
    const uint32_t toBits = g.ld8(to + 0xCu);
    const bool isUnsigned = (g.ld8(to + 0x18u) & 1u) != 0;
    const uint32_t kind = toBits == 8u ? (isUnsigned ? 1u : 2u) : (isUnsigned ? 3u : 4u); // t1
    const uint32_t bytes = toBits >> 3;
    const uint32_t samples = bytes != 0 ? (total - start) / bytes : 0u; // (the game stops at a break 7 with none)
    float f3 = 0.0f;
    const float step = div_s(unsignedToFloat(fromRate), unsignedToFloat(toRate)); // f7
    f0 = unsignedToFloat(toRate);
    const uint32_t count = channels >= 2u ? samples & (0u - channels) : samples; // t9
    ctx->f[0] = f0;
    if (out == 0)
        return finish(total - g.ld32(startAt));
    if (fromRate == toRate)
    {
        setReg(ctx, 4, out);
        setReg(ctx, 5, data);
        setReg(ctx, 6, total);
        setReg(ctx, 7, toBits);
        setReg(ctx, 9, kind);
        call(rdram, ctx, runtime, 0x1D7F70u);
        return finish(total - g.ld32(startAt));
    }
    const auto readSample = [&](uint32_t byteAt, uint32_t halfAt) {
        switch (kind)
        {
        case 2: return cvtsw(static_cast<int8_t>(g.ld8(byteAt)));
        case 1: return cvtsw(static_cast<int32_t>(g.ld8(byteAt)));
        case 3: return cvtsw(static_cast<int32_t>(g.ld16(halfAt)));
        default: return cvtsw(static_cast<int16_t>(g.ld16(halfAt)));
        }
    };
    // the first frame
    for (uint32_t c = 0; c < channels; ++c)
    {
        f3 = readSample(data + c, data + c * 2u);
        g.stf(sp + c * 4u, f3);
    }
    float position = 0.0f; // f1
    if (count == 0)
        return finish(total);
    uint32_t made = 0; // t5
    uint32_t input = 0; // s2
    do
    {
        const float fraction = sub_s(position, unsignedToFloat(static_cast<uint32_t>(cvtws(position)))); // f4
        f0 = unsignedToFloat(static_cast<uint32_t>(cvtws(position)));
        const float next = add_s(position, step); // f5
        for (uint32_t c = 0; c < channels; ++c)
        {
            f3 = readSample(data + input + c, data + input * 2u + c * 2u);
            const float rest = sub_s(1.0f, fraction);
            const float previous = g.ldf(sp + c * 4u);
            const float value = add_s(mul_s(f3, fraction), mul_s(previous, rest));
            g.stf(sp + 0x18u + c * 4u, f3);
            if (kind <= 2u)
                g.st8(out + made, static_cast<uint32_t>(cvtws(value)));
            else
                g.st16(out + made * 2u, static_cast<uint32_t>(cvtws(value)));
            f0 = g.ldf(sp + 0x18u + c * 4u);
            ++made;
            g.stf(sp + c * 4u, f0);
        }
        position = next;
        if (lt_s(1.0f, position))
        {
            f0 = 1.0f;
            do
            {
                position = sub_s(position, 1.0f);
                input += channels;
            } while (lt_s(1.0f, position));
        }
    } while (made < count);
    ctx->f[0] = f0;
    finish(total);
}
