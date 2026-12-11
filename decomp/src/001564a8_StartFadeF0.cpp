// 0x1564A8 StartFadeF0(obj): when obj+0xDC is set and +0xE0 is not: byte +0xEB = 0xFF, +0xE0 = +0xDC = 1, byte +0xE7
// = 0, and the float +0xF0 = (1 - +0xF0 / 0.2) * 0.2 (f0). Returns 0xFF, else +0xDC / +0xE0.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1564A8, StartFadeF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t on = g.ld32(obj + 0xDC);
    if (on == 0)
        return ret(ctx, 0);
    const uint32_t started = g.ld32(obj + 0xE0);
    if (started != 0)
        return ret(ctx, started);
    ctx->f[1] = g.ldf(obj + 0xF0);
    ctx->f[2] = asFloat(0x3E4CCCCDu); // 0.2
    ctx->f[0] = 1.0f;
    ctx->f[1] = FPU_DIV_S(ctx->f[1], ctx->f[2]);
    g.st8(obj + 0xEB, 0xFF);
    g.st32(obj + 0xE0, 1);
    g.st32(obj + 0xDC, 1);
    g.st8(obj + 0xE7, 0);
    ctx->f[0] = FPU_SUB_S(ctx->f[0], ctx->f[1]);
    ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[2]);
    g.stf(obj + 0xF0, ctx->f[0]);
    ret(ctx, 0xFF);
}
