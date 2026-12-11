// 0x2E5A18 ConvertSampleFormat(from, data, offset, to, out, outStart): converts sound samples at data + offset between
// 8 and 16 bits and between signed and unsigned (bit 0 of +0x18 set = unsigned; sizes +0xC). *outStart (or a word of
// the frame) gets where the piece starts in to's terms (ConvertedSoundSize 0x2E4EC8(from, offset, to)), and out
// moves on by that. Each sample becomes (sample + bias) * scale, as a whole number (truncated):
//   8 -> 16 bits: from +8 - offset samples, the scale from gp-0x7D54 / -0x7D50 / -0x7D4C / -0x7D48 (unsigned to
//     unsigned / to signed, signed to unsigned / to signed; biases 0 / -128 / 128 / 0); returns twice from +8;
//   16 -> 8 bits: from +8 / 2 - *outStart samples, scales 1/257-ish (0x3B7F0000 unsigned to unsigned, else
//     0x3B7E0000; biases 0 / -32768 / 32768 / 0); returns from +8 / 2;
//   same size, the sign flipped: (from +8, or from +8 / 2 for 16 bits) - *outStart samples, bias +-128 / +-32768, no
//     scale; returns from +8;
//   same size and sign: copied (0x1D7F70, from +8 bytes) and from +8 returned.
// Other sizes return 0. Without out, nothing is converted (the size is still returned). Leaves f0 as the game does.
// 0x80-byte frame: the start +0, ra +0x10, s5..s0 +0x20..+0x70.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E5A18, ConvertSampleFormat, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4), to = reg(ctx, 7), offset = reg(ctx, 6);
    const uint32_t data = reg(ctx, 5) + offset; // s2
    uint32_t out = reg(ctx, 8);                 // s0
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    const uint32_t startAt = reg(ctx, 9) != 0 ? reg(ctx, 9) : sp; // s5
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], 12 * sizeof(uint64_t));
    const int slotOf[6] = {0x70, 0x60, 0x50, 0x40, 0x30, 0x20}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp + 0x10u, ra);
    const auto finish = [&](uint32_t result) {
        std::memcpy(&ctx->r[16], saved, 12 * sizeof(uint64_t));
        setReg64(ctx, 31, ra);
        setReg(ctx, 2, result);
        retVoid(ctx);
    };
    const uint32_t gp = reg(ctx, 28);

    setReg64(ctx, 5, reg64(ctx, 6));
    setReg64(ctx, 6, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x2E4EC8u);
    const uint32_t start = reg(ctx, 2);
    g.st32(startAt, start);
    if (out != 0)
        out += start;
    const uint32_t size = g.ld32(from + 8u);
    const uint32_t fromBits = g.ld8(from + 0xCu), toBits = g.ld8(to + 0xCu);
    const bool fromUnsigned = (g.ld8(from + 0x18u) & 1u) != 0, toUnsigned = (g.ld8(to + 0x18u) & 1u) != 0;
    // count samples: load one, (+ bias) (* scale), store it
    enum Load { U8, S8, U16, S16 };
    const auto convert = [&](uint32_t count, Load load, float bias, bool scaled, float scale, bool toHalf) {
        if (out == 0 || count == 0)
            return;
        for (uint32_t i = 0; i < count; ++i)
        {
            int32_t sample;
            switch (load)
            {
            case U8: sample = static_cast<int32_t>(g.ld8(data + i)); break;
            case S8: sample = static_cast<int8_t>(g.ld8(data + i)); break;
            case U16: sample = static_cast<int32_t>(g.ld16(data + i * 2u)); break;
            default: sample = static_cast<int16_t>(g.ld16(data + i * 2u)); break;
            }
            float value = add_s(cvtsw(sample), bias);
            if (scaled)
                value = mul_s(value, scale);
            ctx->f[0] = value;
            const uint32_t whole = static_cast<uint32_t>(cvtws(value));
            if (toHalf)
                g.st16(out + i * 2u, whole);
            else
                g.st8(out + i, whole);
        }
    };
    if (fromBits == 8u && toBits == 16u)
    {
        const uint32_t count = size - offset;
        if (fromUnsigned)
        {
            if (toUnsigned)
                convert(count, U8, 0.0f, true, g.ldf(gp - 0x7D54u), true);
            else
                convert(count, U8, fbits(0xC3000000u), true, g.ldf(gp - 0x7D50u), true); // -128
        }
        else if (toUnsigned)
            convert(count, S8, fbits(0x43000000u), true, g.ldf(gp - 0x7D4Cu), true); // 128
        else
            convert(count, S8, 0.0f, true, g.ldf(gp - 0x7D48u), true);
        return finish(size << 1);
    }
    if (fromBits == 16u && toBits == 8u)
    {
        const uint32_t halves = size >> 1, count = halves - g.ld32(startAt);
        if (fromUnsigned)
        {
            if (toUnsigned)
                convert(count, U16, 0.0f, true, fbits(0x3B7F0000u), false);
            else
                convert(count, U16, fbits(0xC7000000u), true, fbits(0x3B7E0000u), false); // -32768
        }
        else if (toUnsigned)
            convert(count, S16, fbits(0x47000000u), true, fbits(0x3B7E0000u), false); // 32768
        else
            convert(count, S16, 0.0f, true, fbits(0x3B7E0000u), false);
        return finish(halves);
    }
    if (fromUnsigned != toUnsigned)
    {
        // the sign flipped, same size
        if (fromBits == 8u)
        {
            if (toBits != 8u)
                return finish(0);
            convert(size - g.ld32(startAt), fromUnsigned ? U8 : S8, fbits(fromUnsigned ? 0xC3000000u : 0x43000000u), false,
                    0.0f, false);
            return finish(size);
        }
        if (fromBits != 16u || toBits != 16u)
            return finish(0);
        convert((size >> 1) - g.ld32(startAt), fromUnsigned ? U16 : S16, fbits(fromUnsigned ? 0xC7000000u : 0x47000000u),
                false, 0.0f, true);
        return finish(size);
    }
    if (fromBits != toBits)
        return finish(0);
    if (out != 0)
    {
        setReg(ctx, 4, out);
        setReg(ctx, 5, data);
        setReg(ctx, 6, g.ld32(from + 8u));
        call(rdram, ctx, runtime, 0x1D7F70u);
    }
    finish(g.ld32(from + 8u));
}
