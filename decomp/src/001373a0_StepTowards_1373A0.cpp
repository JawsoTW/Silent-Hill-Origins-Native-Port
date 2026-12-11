// 0x1373A0 StepTowards_1373A0(obj, entry, f12 target, f13 time): when the value of entry->+0 exists in the table
// +0x310 (func_10F2D0 (0x10F2D0)), it is refreshed (func_10F248 (0x10F248)(.., func_13C330 (0x13C330)(obj))) and its
// level (func_10F330 (0x10F330)) moves towards target by time / entry +0xC without passing it (func_10F2A8
// (0x10F2A8));
// at the target, a level of 0 removes it (func_10F220 (0x10F220)). Otherwise, for a target above 0, it is added
// (func_10F1F0 (0x10F1F0)) at level 0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1373A0, StepTowards_1373A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), entry = arg(ctx, 1);
    const float target = ctx->f[12], time = ctx->f[13];
    const uint32_t table = obj + 0x310;
    auto divide = [&](float a, float b) {
        if (b == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        return FPU_DIV_S(a, b);
    };
    if (call(rdram, ctx, runtime, 0x10F2D0u, {table, g.ld32(entry)}) == 0)
    {
        const float zero = 0.0f;
        if (!setCC(ctx, FPU_C_OLT_S(zero, target)))
        {
            retVoid(ctx);
            return;
        }
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x10F1F0u, {table, g.ld32(entry), where});
        ctx->f[12] = zero;
        call(rdram, ctx, runtime, 0x10F2A8u, {table, g.ld32(entry)});
        retVoid(ctx);
        return;
    }
    const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
    call(rdram, ctx, runtime, 0x10F248u, {table, g.ld32(entry), where});
    call(rdram, ctx, runtime, 0x10F330u, {table, g.ld32(entry)});
    ctx->f[12] = ctx->f[0];
    if (setCC(ctx, FPU_C_OLT_S(target, ctx->f[12])))
    {
        ctx->f[0] = divide(time, g.ldf(entry + 0xC));
        ctx->f[12] = FPU_SUB_S(ctx->f[12], ctx->f[0]);
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], target)))
            ctx->f[12] = target;
    }
    else if (setCC(ctx, FPU_C_OLT_S(ctx->f[12], target)))
    {
        ctx->f[0] = divide(time, g.ldf(entry + 0xC));
        ctx->f[12] = FPU_ADD_S(ctx->f[12], ctx->f[0]);
        if (setCC(ctx, FPU_C_OLT_S(target, ctx->f[12])))
            ctx->f[12] = target;
    }
    else
    {
        ctx->f[0] = 0.0f;
        if (setCC(ctx, FPU_C_EQ_S(ctx->f[12], ctx->f[0])))
            call(rdram, ctx, runtime, 0x10F220u, {table, g.ld32(entry)});
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x10F2A8u, {table, g.ld32(entry)});
    retVoid(ctx);
}
