// 0x2E50D0 ConvertPcmChannels(from, data, start, to, out, startOut): converts PCM sound data from the format
// from (+0 rate, +8 size, +0xC bits, +0xD channels, +0x18 bit 0 unsigned) to the format to.
// startOut (or a word in the frame when it is 0) gets 0x2E4EC8(from, start, to), where the output starts.
// The result is the converted size: size * (to bits / from bits) * (to channels / from channels) *
// (to rate / from rate) as a float, truncated, rounded up to whole to samples ((n - 1 + b) & -b, b = to bits / 8)
// and passed through a float once more. With an out buffer (out + startOut not 0) the samples from data + start on
// are converted: mono to stereo copies each sample twice, stereo to mono averages each pair (8- or 16-bit,
// signed or unsigned as +0x18 says), and anything else is a plain copy of size - start bytes (0x1D7F70).
// The count of samples is (size - start) / (from bits / 8); the loops step as the game's do.
// 0x80-byte frame: the startOut word +0, ra +0x10, s5..s0 +0x20..+0x70.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ; and divu by 0 (from bits under 8) leaves lo all ones and
// the game's break 7 does not stop it, where the real EE traps (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2E50D0, ConvertPcmChannels, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t from = reg(ctx, 4);
    const uint32_t data = reg(ctx, 5);
    const uint32_t start = reg(ctx, 6);
    const uint32_t to = reg(ctx, 7);
    const uint32_t outArg = reg(ctx, 8);
    const uint32_t startOutArg = reg(ctx, 9);
    Frame f(ctx, 0x80);
    const uint32_t sp = f.at(0);
    uint64_t saved[12]; // s0-s5
    std::memcpy(saved, &ctx->r[16], sizeof saved);
    const uint32_t slotOf[6] = {0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0..s5
    for (int i = 0; i < 6; ++i)
    {
        g.st64(sp + slotOf[i], saved[2 * i]);
        g.st64(sp + slotOf[i] + 8u, saved[2 * i + 1]);
    }
    g.st64(sp + 0x10u, reg64(ctx, 31));
    const uint32_t startOut = startOutArg != 0 ? startOutArg : sp;
    setReg(ctx, 19, from);
    setReg(ctx, 18, data);
    setReg(ctx, 16, start);
    setReg(ctx, 20, to);
    setReg(ctx, 21, startOut);
    setReg(ctx, 17, outArg);

    setReg(ctx, 5, start);
    setReg(ctx, 6, to);
    call(rdram, ctx, runtime, 0x2E4EC8u);
    const uint32_t samples = data + start;
    setReg(ctx, 18, samples);
    g.st32(startOut, reg(ctx, 2));

    const auto ufloat = [](uint32_t v) {
        if (static_cast<int32_t>(v) >= 0)
            return cvtsw(static_cast<int32_t>(v));
        const float h = cvtsw(static_cast<int32_t>((v >> 1) | (v & 1u)));
        return add_s(h, h);
    };
    const uint32_t size = g.ld32(from + 8u);
    const uint32_t bytesLeft = size - start;
    const uint32_t toBytes = g.ld8(to + 0xCu) >> 3;
    const float sizeF = ufloat(size);
    const float fromBitsF = cvtsw(g.ld8(from + 0xCu));
    const float fromChF = cvtsw(g.ld8(from + 0xDu));
    const float bitsRatio = div_s(cvtsw(g.ld8(to + 0xCu)), fromBitsF);
    const float chRatio = div_s(cvtsw(g.ld8(to + 0xDu)), fromChF);
    const float formatRatio = mul_s(bitsRatio, chRatio);
    const float toRateF = ufloat(g.ld32(to));
    const float rateRatio = div_s(toRateF, ufloat(g.ld32(from)));
    const int32_t truncated = cvtws(mul_s(sizeF, mul_s(formatRatio, rateRatio)));
    const uint32_t rounded = (static_cast<uint32_t>(truncated) - 1u + toBytes) & (0u - toBytes);
    const float roundedF = ufloat(rounded);
    const int32_t result = cvtws(roundedF);
    setReg(ctx, 16, static_cast<uint32_t>(result));
    ctx->f[0] = roundedF;
    ctx->f[2] = toRateF;
    ctx->f[3] = fromBitsF;
    ctx->f[4] = sizeF;
    std::memcpy(&ctx->f[1], &result, 4);

    const uint32_t fromBitsByte = g.ld8(from + 0xCu);
    const uint32_t fromBytes = fromBitsByte >> 3;
    const uint32_t count = fromBytes != 0 ? bytesLeft / fromBytes : 0xFFFFFFFFu;
    if (outArg != 0)
    {
        const uint32_t out = outArg + g.ld32(startOut);
        setReg(ctx, 17, out);
        if (out != 0)
        {
            const uint32_t fromCh = g.ld8(from + 0xDu);
            bool copy = true;
            if (fromCh == 1u && g.ld8(to + 0xDu) == 2u)
            {
                // Mono to stereo: each sample twice.
                copy = false;
                if (fromBitsByte == 8u)
                {
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        g.st8(out + i * 2u, g.ld8(samples + i));
                        g.st8(out + i * 2u + 1u, g.ld8(samples + i));
                    }
                }
                else
                {
                    for (uint32_t i = 0; i < count; ++i)
                    {
                        g.st16(out + i * 4u, g.ld16(samples + i * 2u));
                        g.st16(out + i * 4u + 2u, g.ld16(samples + i * 2u));
                    }
                }
            }
            else if (fromCh == 2u && g.ld8(to + 0xDu) == 1u)
            {
                // Stereo to mono: the average of each pair.
                copy = false;
                const bool isUnsigned = (g.ld8(from + 0x18u) & 1u) != 0;
                if (fromBitsByte == 8u)
                {
                    if (isUnsigned)
                    {
                        if (count != 0)
                        {
                            uint32_t i = 0, o = 0;
                            do
                            {
                                const uint32_t a = g.ld8(samples + i), b = g.ld8(samples + i + 1u);
                                g.st8(out + o, static_cast<uint8_t>((b + a) >> 1));
                                i += 2u;
                                ++o;
                            } while (i < count);
                        }
                    }
                    else if (count != 0)
                    {
                        uint32_t i = 0, o = 0;
                        do
                        {
                            const int32_t a = static_cast<int8_t>(g.ld8(samples + o * 2u));
                            const int32_t b = static_cast<int8_t>(g.ld8(samples + o * 2u + 1u));
                            const int32_t sum = static_cast<int16_t>(a + b);
                            g.st8(out + o, static_cast<uint8_t>((sum + (sum < 0 ? 1 : 0)) >> 1));
                            i += 2u;
                            ++o;
                        } while (i < count);
                    }
                }
                else
                {
                    if (isUnsigned)
                    {
                        if (count != 0)
                        {
                            uint32_t i = 0, o = 0;
                            do
                            {
                                const uint32_t a = g.ld16(samples + o * 4u), b = g.ld16(samples + o * 4u + 2u);
                                i += 2u;
                                g.st16(out + o * 2u, static_cast<uint16_t>((a + b) >> 1));
                                ++o;
                            } while (i < count);
                        }
                    }
                    else if (count != 0)
                    {
                        uint32_t i = 0, o = 0;
                        do
                        {
                            const int32_t a = static_cast<int16_t>(g.ld16(samples + o * 4u));
                            const int32_t b = static_cast<int16_t>(g.ld16(samples + o * 4u + 2u));
                            const int32_t sum = a + b;
                            i += 2u;
                            g.st16(out + o * 2u, static_cast<uint16_t>((sum + (sum < 0 ? 1 : 0)) >> 1));
                            ++o;
                        } while (i < count);
                    }
                }
            }
            if (copy)
            {
                setReg(ctx, 4, out);
                setReg(ctx, 5, samples);
                setReg(ctx, 6, bytesLeft);
                setReg(ctx, 7, fromBitsByte);
                setReg(ctx, 9, count);
                call(rdram, ctx, runtime, 0x1D7F70u);
            }
        }
    }
    setReg(ctx, 2, static_cast<uint32_t>(result));
    for (int i = 0; i < 6; ++i)
    {
        saved[2 * i] = g.ld64(sp + slotOf[i]);
        saved[2 * i + 1] = g.ld64(sp + slotOf[i] + 8u);
    }
    std::memcpy(&ctx->r[16], saved, sizeof saved);
    setReg64(ctx, 31, g.ld64(sp + 0x10u));
    retVoid(ctx);
}
