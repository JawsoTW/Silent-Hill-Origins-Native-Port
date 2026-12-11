// 0x134DB0 AimFlatAtTargetAndPose(obj, who): obj->+0x1A34 = who, obj->+0x1A58 = 1; aims obj->+0x1A40 at the
// target from Call188060Ex (0x188460) as AimFlatAtTarget (0x134C10) does; then by who->+0x110 (1, 0, other) adds
// the named slot obj + 0x15D0 / 0x15D8 / 0x15E8 to obj + 0x320 with GetOrAddNamedSlot1 (0x19FF28)(.., 1), and obj +
// 0x15E0 with 0; obj->+0x1874 = 0; returns what the last call returned
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x134DB0, AimFlatAtTargetAndPose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), who = arg(ctx, 1);
    const uint64_t objWhole = reg64(ctx, 4);
    const Frame frame(ctx, 0x90);
    const uint32_t target = frame.at(0x10), here = frame.at(0x20), aim = obj + 0x1A40, anim = obj + 0x320;
    g.st32(obj + 0x1A34, who);
    g.st32(obj + 0x1A58, 1);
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
    const uint32_t pose = g.ld32(who + 0x110);
    const uint32_t slot = pose == 1 ? obj + 0x15D0 : pose == 0 ? obj + 0x15D8 : obj + 0x15E8;
    call(rdram, ctx, runtime, 0x19FF28u, {anim, slot, 1});
    call(rdram, ctx, runtime, 0x19FF28u, {anim, obj + 0x15E0, 0});
    g.st32(obj + 0x1874, 0);
    retVoid(ctx);
}
