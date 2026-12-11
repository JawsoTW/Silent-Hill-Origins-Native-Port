// 0x2ECA28 SetVoiceVolume2ECA28 (sound): writes the left / right volume word of a voice (sound +0x20 -> the voice v; v +0 the channel, whose +0x10
// gets (right) | (left << 16)). The level is v +0x54 * v +0x60. With +0x14 bits 3-4 the two levels +0x18 / +0x1C are used
// as they are (scaled by the float at gp-0x7D10); with bit 5 nothing is written; else the pan (+0x64 when +0x70 is set,
// else +0x58) is centred, scaled by the output mode (+4 -> +0x20 -> +0x664: 2 none, 3 by gp-0x7D0C) and split into right
// = pan + 0.5 and left = 1 - right, each through the game's table square root (exponent halved, mantissa from the s16
// table at 0x684400), scaled by gp-0x7D08. The float to int conversions truncate
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x2ECA28, SetVoiceVolume2ECA28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = g.ld32(arg(ctx, 0) + 0x20), gp = reg(ctx, 28);
    const uint32_t flags = g.ld32(voice + 0x14), channel = g.ld32(voice + 0);
    float *const f = ctx->f;
    f[0] = g.ldf(voice + 0x54);
    const float level = mul_s(f[0], g.ldf(voice + 0x60));
    uint32_t left, right;
    if (flags & 0x18)
    {
        const float k = g.ldf(gp - 0x7D10);
        left = static_cast<uint32_t>(cvtws(mul_s(mul_s(g.ldf(voice + 0x18), level), k)));
        right = static_cast<uint32_t>(cvtws(mul_s(mul_s(g.ldf(voice + 0x1C), level), k)));
        f[0] = std::bit_cast<float>(right);
    }
    else if (flags & 0x20)
    {
        ret(ctx, flags & 0x20);
        return;
    }
    else
    {
        float pan = sub_s(g.ldf(voice + (g.ld32(voice + 0x70) != 0 ? 0x64 : 0x58)), 0.5f);
        const uint32_t mode = g.ld32(g.ld32(g.ld32(voice + 4) + 0x20) + 0x664);
        if (mode == 2)
            pan = mul_s(pan, 0.0f);
        else if (mode == 3)
            pan = mul_s(pan, g.ldf(gp - 0x7D0C));
        const float r = add_s(pan, 0.5f), l = sub_s(1.0f, r);
        // the game's square root: halve the exponent, take the mantissa's root from the table at 0x684400
        auto root = [&](uint32_t bits) {
            const uint32_t e = (bits >> 23) - 0x7F;
            uint32_t m = bits & 0x7FFFFF;
            const int32_t eh = static_cast<int32_t>(e << 16);
            if (e & 1)
                m |= 0x800000;
            const uint32_t t = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(0x684400u + ((m >> 16) << 1)))));
            return (t << 16) | (static_cast<uint32_t>((eh >> 17) + 0x7F) << 23);
        };
        const uint32_t lb = eq_s(l, 0.0f) ? std::bit_cast<uint32_t>(l) : root(std::bit_cast<uint32_t>(l));
        const uint32_t rb = eq_s(r, 0.0f) ? std::bit_cast<uint32_t>(r) : root(std::bit_cast<uint32_t>(r));
        const float k = g.ldf(gp - 0x7D08);
        const float lv = mul_s(mul_s(std::bit_cast<float>(lb), level), k);
        f[0] = mul_s(mul_s(std::bit_cast<float>(rb), level), k);
        left = static_cast<uint32_t>(cvtws(lv));
        right = static_cast<uint32_t>(cvtws(f[0]));
    }
    g.st32(channel + 0x10, right | (left << 16));
    ret(ctx, left << 16);
}
