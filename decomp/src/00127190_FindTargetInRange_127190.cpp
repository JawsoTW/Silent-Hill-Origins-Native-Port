// 0x127190 FindTargetInRange_127190(obj, f12 range): the player's target (func_1D8030 (0x1D8030)()->+0x14) is
// returned when its methods +0x34/+0x100 (alive) and +0x48/+0x38 (on +0x44) say yes, +0x34/+0x160 says yes, +0xF68 is
// not 1, +0x48/+0x48 says no, and it lies within range of obj on the ground plane (func_13C308 (0x13C308)(obj, &at)
// less
// func_13C330 (0x13C330)(target), y dropped); else 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x127190, FindTargetInRange_127190, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float range = ctx->f[12];
    const Frame frame(ctx, 0x60);
    const uint32_t at = frame.at(0);
    const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
    const uint32_t vtable = g.ld32(target + 0x34);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x100));
    const uint32_t method = g.ld32(vtable + 0x104);
    setReg(ctx, 3, vtable);
    setReg(ctx, 2, method);
    call(rdram, ctx, runtime, method, {target + delta});
    if (reg(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t body = target + 0x44;
    const uint32_t vtable2 = g.ld32(body + 0x4);
    const int32_t delta2 = static_cast<int16_t>(g.ld16(vtable2 + 0x38));
    const uint32_t method2 = g.ld32(vtable2 + 0x3C);
    setReg(ctx, 3, vtable2);
    setReg(ctx, 2, method2);
    call(rdram, ctx, runtime, method2, {body + delta2});
    if (reg(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vtable3 = g.ld32(target + 0x34);
    const int32_t delta3 = static_cast<int16_t>(g.ld16(vtable3 + 0x160));
    const uint32_t method3 = g.ld32(vtable3 + 0x164);
    setReg(ctx, 3, vtable3);
    setReg(ctx, 2, method3);
    call(rdram, ctx, runtime, method3, {target + delta3});
    if (reg(ctx, 2) == 0 || g.ld32(target + 0xF68) == 1)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t vtable4 = g.ld32(body + 0x4);
    const int32_t delta4 = static_cast<int16_t>(g.ld16(vtable4 + 0x48));
    const uint32_t method4 = g.ld32(vtable4 + 0x4C);
    setReg(ctx, 3, vtable4);
    setReg(ctx, 2, method4);
    call(rdram, ctx, runtime, method4, {body + delta4});
    if (reg(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x13C308u, {obj, at});
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {target});
    ctx->f[2] = FPU_SUB_S(g.ldf(at + 0), g.ldf(where + 0));
    g.stf(at + 0, ctx->f[2]);
    ctx->f[1] = FPU_SUB_S(g.ldf(at + 4), g.ldf(where + 4));
    g.stf(at + 4, ctx->f[1]);
    ctx->f[3] = FPU_SUB_S(g.ldf(at + 8), g.ldf(where + 8));
    g.stf(at + 8, ctx->f[3]);
    g.st32(at + 4, 0);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
    ctx->f[0] = g.ldf(at + 4);
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(range, range);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[0]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[3]);
    const bool outside = setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[2]));
    ret(ctx, outside ? 0 : target);
}
