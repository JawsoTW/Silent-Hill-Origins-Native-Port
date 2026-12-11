// 0x134C10 AimFlatAtTarget(obj, v): obj->+0x1B80 = v; the target point from Call188060Ex (0x188460)(on the
// stack, v passed on) minus GetPart40 (0x13C330)(obj) goes to obj->+0x1A40 with its y cleared; made unit length
// (Dot3 (0x1190B0) and a square root, kept as it is when that is not over 0) when it is not zero, else
// replaced by GetPart30 (0x13C3C0)(obj); obj->+0x1874 = 0; returns what the last call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x134C10, AimFlatAtTarget, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t objWhole = reg64(ctx, 4);
    const Frame frame(ctx, 0x80);
    const uint32_t target = frame.at(0x10), here = frame.at(0x20), aim = obj + 0x1A40;
    g.st32(obj + 0x1B80, arg(ctx, 1));
    setReg(ctx, 4, target);
    call(rdram, ctx, runtime, 0x188460u);
    setReg64(ctx, 4, objWhole);
    const uint32_t part = call(rdram, ctx, runtime, 0x13C330u);
    g.stu64(here, g.ldu64(part));
    g.st32(here + 8, g.ld32(part + 8));
    for (uint32_t k = 0; k < 12; k += 4)
        g.stf(aim + k, FPU_SUB_S(g.ldf(target + k), g.ldf(here + k)));
    g.st32(aim + 4, 0);
    const float x = g.ldf(aim + 0), y = g.ldf(aim + 4), z = g.ldf(aim + 8);
    const float len2 = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z));
    if (setCC(ctx, FPU_C_LT_S(0.0f, len2)))
    {
        call(rdram, ctx, runtime, 0x1190B0u, {aim, aim});
        const float len = FPU_SQRT_S(ctx->f[0]);
        const float k = setCC(ctx, FPU_C_LT_S(0.0f, len)) ? FPU_DIV_S(1.0f, len) : len;
        const float nx = FPU_MUL_S(g.ldf(aim + 0), k);
        const float ny = FPU_MUL_S(g.ldf(aim + 4), k);
        const float nz = FPU_MUL_S(g.ldf(aim + 8), k);
        g.stf(aim + 0, nx);
        g.stf(aim + 4, ny);
        g.stf(aim + 8, nz);
        ctx->f[0] = nx;
    }
    else
    {
        setReg64(ctx, 4, objWhole);
        const uint32_t fwd = call(rdram, ctx, runtime, 0x13C3C0u);
        g.stu64(aim, g.ldu64(fwd));
        g.st32(aim + 8, g.ld32(fwd + 8));
    }
    g.st32(obj + 0x1874, 0);
    retVoid(ctx);
}
