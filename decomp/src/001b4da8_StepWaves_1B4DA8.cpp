// 0x1B4DA8 StepWaves_1B4DA8(obj, f12 = dt): when +0x18 is set, advances the three phases +0x20 .. +0x28 by dt
// (back to 0 past the limits at 0x69C3A0) and sets +0x2C .. +0x34 = 0x26C590(phase * scale (0x6F8690) * 2 * 3.142).
// Returns 0 when +0x18 is not set. The function list runs this entry on into the next functions; only this first
// function is written here.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1B4DA8, StepWaves_1B4DA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    Frame f(ctx, 0x70);
    {
        uint64_t q[10];
        std::memcpy(q, &ctx->r[16], 80);
        const uint32_t offs[5] = {0x50u, 0x40u, 0x30u, 0x20u, 0x10u}; // s0 .. s4
        for (uint32_t k = 0; k < 5; ++k)
        {
            g.st64(f.at(offs[k]), q[k * 2]);
            g.st64(f.at(offs[k] + 8u), q[k * 2 + 1]);
        }
        g.st64(f.at(0u), reg64(ctx, 31));
        g.stf(f.at(0x60u), ctx->f[20]);
        g.stf(f.at(0x68u), ctx->f[21]);
    }
    if (g.ld32(obj + 0x18u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const float pi = asFloat(0x40491687u);
    for (uint32_t k = 0; k < 3; ++k)
    {
        const uint32_t phase = obj + 0x20u + k * 4u;
        const float next = FPU_ADD_S(g.ldf(phase), dt);
        g.stf(phase, next);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(0x69C3A0u + k * 4u), next)))
            g.st32(phase, 0);
        const float x = FPU_MUL_S(g.ldf(phase), g.ldf(0x6F8690u + k * 4u));
        ctx->f[12] = FPU_MUL_S(FPU_ADD_S(x, x), pi);
        call(rdram, ctx, runtime, 0x26C590u, {});
        g.stf(obj + 0x2Cu + k * 4u, ctx->f[0]);
    }
    retVoid(ctx);
}
