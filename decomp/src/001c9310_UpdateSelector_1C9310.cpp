// 0x1C9310 UpdateSelector_1C9310(sel, f12 dt): while +0x398 (moving) is set, eases the three values +0x39C/3A0/3A4
// from choice +0x3A8's row of the table at 0x69F9A0 (12 bytes each) to choice +0x3AC's with 0x1B40B8 (progress,
// value, dt, rate 0.7, from, to; the progress of the first two goes in stack copies of +0x3B0, the third is +0x3B0
// itself). Once it is done: +0x398 = 0, +0x3A8 = +0x3AC, +0x3C8 = +0x3CC[that]. While +0x3B4 (sliding) is set, eases
// the current entry's angle (+0x2E8 + 0x28 * +0x3C8) from +0x3B8 to +0x3BC at rate 0.4 (progress +0x3C0); once done
// +0x3B4 = 0, the angle is wrapped (360 -> 0, below 0 -> +360) and if 0x1CA198(sel) agrees, 0x1CA2D8(sel) and
// +0x26C = +0x270 = 1. Returns 1 then, else the last flag (0 or the 0x1CA198 result).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C9310, UpdateSelector_1C9310, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sel = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x60);
    {
        uint64_t q[6];
        std::memcpy(q, &ctx->r[16], 48);
        const uint32_t offs[3] = {0x40u, 0x30u, 0x20u}; // s0 .. s2
        for (uint32_t k = 0; k < 3; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0x10u), reg64(ctx, 31));
        g.stf(f.at(0x50u), ctx->f[20]);
        g.stf(f.at(0x58u), ctx->f[21]);
    }
    const float rate = asFloat(0x3F333333u);
    auto ease = [&](uint32_t progress, uint32_t value, float rateF, float from, float to)
    {
        ctx->f[12] = dt;
        ctx->f[13] = rateF;
        ctx->f[14] = from;
        ctx->f[15] = to;
        return call(rdram, ctx, runtime, 0x1B40B8u, {progress, value});
    };
    if (g.ld32(sel + 0x398u) != 0)
    {
        const uint32_t table = 0x69F9A0u;
        const float p = g.ldf(sel + 0x3B0u);
        g.stf(f.at(4u), p);
        g.stf(f.at(0), p);
        uint32_t done = 0;
        for (uint32_t k = 0; k < 3; ++k)
        {
            const uint32_t fromAt = g.ld32(sel + 0x3A8u) * 12u + table + k * 4u;
            const uint32_t toAt = g.ld32(sel + 0x3ACu) * 12u + table + k * 4u;
            if (k == 1)
                setReg(ctx, 6, table + 4u); // the game's row base, left in a2
            done = ease(k == 2 ? sel + 0x3B0u : f.at(k * 4u), sel + 0x39Cu + k * 4u, rate, g.ldf(fromAt), g.ldf(toAt));
        }
        const uint32_t moving = done != 0 ? 1u : 0u;
        g.st32(sel + 0x398u, moving);
        if (moving == 0)
        {
            const uint32_t next = g.ld32(sel + 0x3ACu);
            g.st32(sel + 0x3A8u, next);
            setReg(ctx, 3, sel + (next << 2));
            g.st32(sel + 0x3C8u, g.ld32(sel + (next << 2) + 0x3CCu));
        }
    }
    const uint32_t sliding = g.ld32(sel + 0x3B4u);
    if (sliding == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t entry = sel + 0x2E8u + g.ld32(sel + 0x3C8u) * 0x28u;
    const uint32_t done = ease(sel + 0x3C0u, entry, asFloat(0x3ECCCCCDu), g.ldf(sel + 0x3B8u), g.ldf(sel + 0x3BCu));
    const uint32_t still = done != 0 ? 1u : 0u;
    g.st32(sel + 0x3B4u, still);
    if (still != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t angleAt = sel + 0x2E8u + g.ld32(sel + 0x3C8u) * 0x28u;
    setReg(ctx, 3, angleAt);
    const float angle = g.ldf(angleAt);
    if (setCC(ctx, FPU_C_EQ_S(angle, 360.0f)))
        g.st32(angleAt, 0);
    else if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
        g.stf(angleAt, FPU_ADD_S(angle, 360.0f));
    const uint32_t agreed = call(rdram, ctx, runtime, 0x1CA198u, {sel});
    if (agreed == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x1CA2D8u, {sel});
    g.st32(sel + 0x270u, 1);
    g.st32(sel + 0x26Cu, 1);
    ret(ctx, 1);
}
