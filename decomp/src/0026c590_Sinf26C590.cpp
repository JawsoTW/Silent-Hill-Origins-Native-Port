// 0x26C590 Sinf26C590(x) (C library sinf): |x| <= pi/4 (bits 0x3F490FD8): __kernel_sinf 0x2722B8(x, 0, 0).
// Inf / NaN: x - x. Otherwise n = 0x270368 __ieee754_rem_pio2f(x, y[2] on the stack) and by n & 3 the kernel
// 0x271810 cos(y0, y1) / 0x2722B8 sin(y0, y1, 1), negated where the quadrant needs it.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstring>

PS2X_DECOMP(0x26C590, Sinf26C590, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const uint32_t ix = bits & 0x7FFFFFFFu;
    if (static_cast<int32_t>(ix) <= 0x3F490FD8)
    {
        setReg(ctx, 2, 0);
        setReg(ctx, 3, 0x7FFFFFFF);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x2722B8u, {0u});
        ctx->pc = reg(ctx, 31);
        return;
    }
    if (static_cast<int32_t>(ix) > 0x7F7FFFFF)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 3, 0x7FFFFFFF);
        ctx->f[0] = sub_s(x, x);
        ctx->pc = reg(ctx, 31);
        return;
    }
    const uint32_t y = stackFrame.at(0);
    const uint32_t quadrant = call(rdram, ctx, runtime, 0x270368u, {y}) & 3u;
    setReg(ctx, 3, quadrant);
    setReg(ctx, 2, quadrant < 2 ? 1 : 2);
    ctx->f[12] = g.ldf(y);
    ctx->f[13] = g.ldf(y + 4u);
    switch (quadrant)
    {
    case 0: call(rdram, ctx, runtime, 0x2722B8u, {1u}); break;
    case 1: call(rdram, ctx, runtime, 0x271810u, {}); break;
    case 2: call(rdram, ctx, runtime, 0x2722B8u, {1u}); ctx->f[0] = neg_s(ctx->f[0]); break;
    default: call(rdram, ctx, runtime, 0x271810u, {}); ctx->f[0] = neg_s(ctx->f[0]); break;
    }
    ctx->pc = reg(ctx, 31);
}
