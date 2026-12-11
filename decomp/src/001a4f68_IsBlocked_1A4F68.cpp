// 0x1A4F68 IsBlocked_1A4F68(a, b, f12 height): raises both points by height and asks the collision world
// (0x178E58(*(*0x33870C + 0xC))) for a clear line between them (0x218558(world, &a', &b', 0)). Returns 1 when it is
// blocked (the answer xor 1).
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1A4F68, IsBlocked_1A4F68, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    const float height = ctx->f[12];
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20u), reg64(ctx, 31));
    const uint32_t pa = f.at(0), pb = f.at(0x10u);
    for (uint32_t k = 0; k < 12; k += 4)
    {
        g.st32(pa + k, g.ld32(a + k));
        g.st32(pb + k, g.ld32(b + k));
    }
    ctx->f[0] = FPU_ADD_S(g.ldf(pa + 4u), height);
    ctx->f[1] = FPU_ADD_S(g.ldf(pb + 4u), height);
    g.stf(pa + 4u, ctx->f[0]);
    g.stf(pb + 4u, ctx->f[1]);
    const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xCu)});
    call(rdram, ctx, runtime, 0x218558u, {world, pa, pb, 0});
    setReg64(ctx, 2, reg64(ctx, 2) ^ 1u);
    retVoid(ctx);
}
