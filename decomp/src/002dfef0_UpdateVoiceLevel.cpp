// 0x2DFEF0 UpdateVoiceLevel(voice): works out a voice's level (+0x58) and moves it to its place in the playing list
// at gp-0x6FD0, kept in falling level order (next +0, prev +4). With a volume (+0x18) above 0 the level is the gain
// mixed with +0x50 by +0x54: gain * (1 - p) + +0x50 * p. The gain is 1, unless the sound is 3D (bit 1 of
// *(+0x28)+0x54): then it is 0 outside the maximum distance +0x4C from the listener (0x6843E0), 1 inside the minimum
// +0x48, else volume * (max - d) / ((d - min) * gp-0x73E0 + (max - min)); the distance d is a table square root
// (the mantissa's top bits index the halfwords at 0x684400, the exponent is halved). A voice already listed
// (bit 0 of +0xC) is walked next / prev until its neighbours bracket the level (2 and -1 past the ends); a new one
// is inserted before the first lower one. Bit 0 of +0xC is set; v0 is +0xC.
// 0x10-byte frame: the listener offset +0..+8.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "upper_fpu.h"

PS2X_DECOMP(0x2DFEF0, UpdateVoiceLevel, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t voice = reg(ctx, 4);
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint32_t list = reg(ctx, 28) - 0x6FD0u;
    const uint32_t kListener = 0x6843E0u, kRootTable = 0x684400u;
    float f0;
    g.st32(voice + 0x58u, 0);
    const float volume = g.ldf(voice + 0x18u);
    f0 = volume;
    if (lt_s(g.ldf(voice + 0x58u), volume))
    {
        float gain = 1.0f; // f6
        if ((g.ld32(g.ld32(voice + 0x28u) + 0x54u) >> 1) & 1u)
        {
            const float maxDist = g.ldf(voice + 0x4Cu), minDist = g.ldf(voice + 0x48u);
            const float dy = sub_s(g.ldf(kListener + 4u), g.ldf(voice + 0x34u));
            const float dz = sub_s(g.ldf(kListener + 8u), g.ldf(voice + 0x38u));
            const float dx = sub_s(g.ldf(kListener), g.ldf(voice + 0x30u));
            g.stf(sp + 4u, dy);
            g.stf(sp + 8u, dz);
            g.stf(sp, dx);
            const float d2 = add_s(add_s(mul_s(dx, dx), mul_s(dy, dy)), mul_s(dz, dz));
            if (!lt_s(d2, mul_s(maxDist, maxDist)))
                gain = 0.0f; // out of range
            else
            {
                uint32_t bits = std::bit_cast<uint32_t>(d2);
                if (!eq_s(d2, 0.0f)) // the table square root
                {
                    const uint32_t e = (bits >> 23) - 0x7Fu, mantissa = bits & 0x7FFFFFu;
                    const uint32_t m = (e & 1u) ? mantissa | 0x800000u : mantissa;
                    const uint32_t root = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(kRootTable + (m >> 16) * 2u))));
                    const uint32_t exp = static_cast<uint32_t>((static_cast<int32_t>(e << 16) >> 17) + 0x7F);
                    bits = root << 16 | exp << 23;
                }
                const float d = fbits(bits);
                if (lt_s(d, minDist))
                    gain = 1.0f;
                else
                {
                    const float range = sub_s(maxDist, minDist), over = sub_s(d, minDist);
                    gain = mul_s(div_s(sub_s(range, over), add_s(mul_s(over, g.ldf(reg(ctx, 28) - 0x73E0u)), range)), g.ldf(voice + 0x18u));
                }
            }
        }
        f0 = 0.0f;
        if (lt_s(0.0f, gain))
        {
            const float p = g.ldf(voice + 0x54u);
            f0 = p;
            g.stf(voice + 0x58u, add_s(mul_s(gain, sub_s(1.0f, p)), mul_s(g.ldf(voice + 0x50u), p)));
        }
    }
    const auto linkBefore = [&](uint32_t at) { // voice goes in front of at
        g.st32(voice, at);
        g.st32(voice + 4u, g.ld32(at + 4u));
        g.st32(g.ld32(at + 4u), voice);
        g.st32(at + 4u, voice);
    };
    if (g.ld32(voice + 0xCu) & 1u) // listed: walk to its place
    {
        const float level = g.ldf(voice + 0x58u);
        uint32_t at = voice;
        for (;;)
        {
            const uint32_t next = g.ld32(at), prev = g.ld32(at + 4u);
            const float above = next != list ? g.ldf(next + 0x58u) : 2.0f;
            f0 = prev != list ? g.ldf(prev + 0x58u) : -1.0f;
            if (lt_s(above, level))
                at = g.ld32(at);
            else if (lt_s(level, f0))
                at = g.ld32(at + 4u);
            else
                break;
        }
        if (at != voice)
        {
            g.st32(g.ld32(voice + 4u), g.ld32(voice)); // unlinked
            g.st32(g.ld32(voice) + 4u, g.ld32(voice + 4u));
            g.st32(voice + 4u, g.ld32(at + 4u));
            g.st32(voice, at);
            g.st32(g.ld32(at + 4u), voice);
            g.st32(at + 4u, voice);
        }
    }
    else
    {
        g.st32(g.ld32(voice + 4u), g.ld32(voice));
        g.st32(g.ld32(voice) + 4u, g.ld32(voice + 4u));
        uint32_t at = g.ld32(list);
        const float level = g.ldf(voice + 0x58u);
        while (at != list)
        {
            f0 = g.ldf(at + 0x58u);
            if (lt_s(level, f0))
                break;
            at = g.ld32(at);
        }
        linkBefore(at); // before the first lower one, or at the end
    }
    g.st32(voice + 0xCu, g.ld32(voice + 0xCu) | 1u);
    ctx->f[0] = f0;
    setReg(ctx, 2, g.ld32(voice + 0xCu));
    retVoid(ctx);
}
