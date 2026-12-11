// 0x1DA5B8 Bilinear64_33A640(x f12, y f13): bilinear sample of the 64 x 64 float table at 0x33A640 ([x][y], rows of
// 0x100 bytes, wrapping at 64): cells from the truncated x / y, weights x - 0x26C4A8(x) and y - 0x26C4A8(y).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1DA5B8, Bilinear64_33A640, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x33A640u;
    const float x = ctx->f[12], y = ctx->f[13];
    const uint32_t y0 = static_cast<uint32_t>(cvtWS(y)) & 0x3Fu, x0 = static_cast<uint32_t>(cvtWS(x)) & 0x3Fu;
    const uint32_t y1 = (y0 + 1u) & 0x3Fu, x1 = (x0 + 1u) & 0x3Fu;
    ctx->f[0] = asFloat(static_cast<uint32_t>(cvtWS(x)));
    call(rdram, ctx, runtime, 0x26C4A8u);
    const float fx = FPU_SUB_S(x, ctx->f[0]);
    ctx->f[12] = y;
    call(rdram, ctx, runtime, 0x26C4A8u);
    const float fy = FPU_SUB_S(y, ctx->f[0]);
    const float t00 = g.ldf(kTable + (x0 << 8) + (y0 << 2)), t01 = g.ldf(kTable + (x0 << 8) + (y1 << 2));
    const float t10 = g.ldf(kTable + (x1 << 8) + (y0 << 2)), t11 = g.ldf(kTable + (x1 << 8) + (y1 << 2));
    const float a = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(t10, t00), fx), t00);
    const float b = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(t11, t01), fx), t01);
    ctx->f[3] = t00;
    ctx->f[2] = t01;
    ctx->f[1] = a;
    ctx->f[0] = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(b, a), fy), a);
    setReg(ctx, 3, kTable + (x1 << 8) + (y1 << 2));
    setReg(ctx, 2, 0x33A640u);
    retVoid(ctx);
}
