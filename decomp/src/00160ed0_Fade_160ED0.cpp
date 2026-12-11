// 0x160ED0 Fade_160ED0(obj, dt in f12): steps the fade state +0x64 (0 off: returns 0; 1 rising: level +0x68 +=
// dt * +0x5C up to 1, then state 2; 2 full: with +0x58 set goes to 3; 3 falling: level -= dt * +0x60 down to 0, then
// state 0; a speed of 0 jumps at once) and returns in f0 +0x44 * sin(level * pi / 2) for the moving states, else
// +0x44 (states 2 and others) or 0 (state 0). The sine is Sinf (0x26C590).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.le.s / c.eq.s compares follow IEEE rules (NaN, Inf,
// denormals) where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x160ED0, Fade_160ED0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x20);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x64));
    ctx->f[3] = 1.0f;
    const auto flat = [&] { // f0 = 1.0 * amplitude
        ctx->f[0] = mul_s(ctx->f[3], g.ldf(obj + 0x44));
        retVoid(ctx);
    };
    switch (state)
    {
    case 0:
        ctx->f[0] = 0.0f;
        setReg(ctx, 2, 1);
        return retVoid(ctx);
    case 1:
    {
        const float speed = g.ldf(obj + 0x5C);
        ctx->f[2] = speed;
        ctx->f[1] = mul_s(dt, speed);
        const float level = add_s(g.ldf(obj + 0x68), ctx->f[1]);
        ctx->f[0] = level;
        g.stf(obj + 0x68, level);
        setReg(ctx, 2, 1);
        bool full = le_s(1.0f, level);
        if (!full)
        {
            ctx->f[0] = 0.0f;
            full = eq_s(speed, 0.0f);
        }
        if (full)
        {
            g.stf(obj + 0x68, 1.0f);
            g.st32(obj + 0x64, 2);
            setReg(ctx, 2, 2);
        }
        break;
    }
    case 2:
        if (g.ld32(obj + 0x58) == 0)
        {
            setReg(ctx, 2, 3);
            return flat();
        }
        g.stf(obj + 0x68, 1.0f);
        g.st32(obj + 0x64, 3);
        setReg(ctx, 2, 3);
        return flat();
    case 3:
    {
        const float speed = g.ldf(obj + 0x60);
        ctx->f[3] = speed;
        ctx->f[1] = mul_s(dt, speed);
        ctx->f[2] = 0.0f;
        const float level = sub_s(g.ldf(obj + 0x68), ctx->f[1]);
        ctx->f[0] = level;
        g.stf(obj + 0x68, level);
        setReg(ctx, 2, 3);
        if (le_s(level, 0.0f) || eq_s(speed, 0.0f))
        {
            g.stf(obj + 0x68, 0.0f);
            g.st32(obj + 0x64, 0);
        }
        break;
    }
    default:
        setReg(ctx, 2, state < 2 ? 1u : 3u);
        return flat();
    }
    ctx->f[0] = std::bit_cast<float>(0x40490FD0u); // pi as the game has it
    ctx->f[1] = 0.5f;
    ctx->f[12] = mul_s(mul_s(g.ldf(obj + 0x68), ctx->f[0]), 0.5f);
    call(rdram, ctx, runtime, 0x26C590u);
    ctx->f[3] = ctx->f[0];
    ctx->f[0] = mul_s(ctx->f[3], g.ldf(obj + 0x44));
    retVoid(ctx);
}
