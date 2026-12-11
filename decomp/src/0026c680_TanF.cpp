// 0x26C680 TanF(x) (C library tanf, f12 -> f0): |x| <= pi/4 goes straight to the kernel 0x2723C0(x, 0, 1); Inf or
// NaN returns x - x; otherwise reduces x with 0x270368 (rem_pio2f, two floats on the stack) and calls the kernel
// with them and 1 - 2 * (n & 1).
#include <cstring>
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x26C680, TanF, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const float x = ctx->f[12];
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    const int32_t ix = static_cast<int32_t>(bits & 0x7FFFFFFFu);
    setReg(ctx, 3, 0x7FFFFFFF);
    if (ix <= 0x3F490FDA)
    {
        setReg(ctx, 2, 0);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x2723C0u, {1});
    }
    else if (ix > 0x7F7FFFFF)
    {
        setReg(ctx, 2, 1);
        setReg(ctx, 4, static_cast<uint32_t>(ix));
        ctx->f[0] = sub_s(x, x);
    }
    else
    {
        const uint32_t y = stackFrame.at(0);
        const uint32_t n = call(rdram, ctx, runtime, 0x270368u, {y});
        setReg(ctx, 2, (n & 1) << 1);
        ctx->f[12] = g.ldf(y);
        ctx->f[13] = g.ldf(y + 4);
        call(rdram, ctx, runtime, 0x2723C0u, {1 - ((n & 1) << 1)});
    }
    ctx->pc = reg(ctx, 31);
}
