// 0x148630 IsNearPart40(a, b): 1 if the squared distance between the points at +0x40 of a->+0x40 and of b->+0x40 is
// below 0.0001 (the difference goes to a 16-byte stack frame), else 0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x148630, IsNearPart40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t sp = reg(ctx, 29) - 0x10;
    const uint32_t pa = g.ld32(arg(ctx, 0) + 0x40) + 0x10, pb = g.ld32(arg(ctx, 1) + 0x40) + 0x10;
    ctx->f[2] = g.ldf(pa + 0x30);
    ctx->f[0] = g.ldf(pb + 0x30);
    ctx->f[2] = FPU_SUB_S(ctx->f[2], ctx->f[0]);
    g.stf(sp, ctx->f[2]);
    ctx->f[0] = g.ldf(pb + 0x34);
    ctx->f[3] = g.ldf(pa + 0x34);
    ctx->f[3] = FPU_SUB_S(ctx->f[3], ctx->f[0]);
    g.stf(sp + 4, ctx->f[3]);
    ctx->f[1] = g.ldf(pa + 0x38);
    ctx->f[0] = g.ldf(pb + 0x38);
    ctx->f[1] = FPU_SUB_S(ctx->f[1], ctx->f[0]);
    g.stf(sp + 8, ctx->f[1]);
    ctx->f[2] = FPU_MUL_S(ctx->f[2], ctx->f[2]);
    ctx->f[0] = asFloat(0x38D1B717u); // 0.0001
    ctx->f[3] = FPU_MUL_S(ctx->f[3], ctx->f[3]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[3]);
    ctx->f[2] = FPU_ADD_S(ctx->f[2], ctx->f[1]);
    const bool near = setCC(ctx, FPU_C_LT_S(ctx->f[2], ctx->f[0]));
    setReg(ctx, 29, sp + 0x10);
    ret(ctx, near ? 1 : 0);
}
