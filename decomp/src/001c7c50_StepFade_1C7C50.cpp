// 0x1C7C50 StepFade_1C7C50(obj): while +0x2A4 is set, moves the value +0x2B0 toward +0x2B8 with 0x1B4078(obj +0x2B0,
// obj +0x2B8, f13 = 0.2, f14 = +0x2B4, f15 = 0, f16 = 1) and keeps +0x2A4 = whether it is still moving. Returns that
// (0 when it was not set). The function list runs this entry on into the next functions; only this first function
// is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C7C50, StepFade_1C7C50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    if (g.ld32(obj + 0x2A4u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ctx->f[13] = asFloat(0x3E4CCCCDu);
    ctx->f[14] = g.ldf(obj + 0x2B4u);
    ctx->f[15] = 0.0f;
    ctx->f[16] = 1.0f;
    const uint32_t moving = call(rdram, ctx, runtime, 0x1B4078u, {obj + 0x2B0u, obj + 0x2B8u}) != 0 ? 1u : 0u;
    g.st32(obj + 0x2A4u, moving);
    ret(ctx, moving);
}
