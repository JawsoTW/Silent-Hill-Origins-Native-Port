// 0x1C1380 Call1B4198At2A0(obj): returns 0x1B4198(obj + 0x2AC, word obj+0x2A8, word obj+0x2A4, obj + 0x2A0, t0 = the
// +0x2A4 word; f13 = 0.25, f14 = float obj+0x2B0) != 0. The two words go through the stack (0x30-byte frame, return
// address at +0x20) and come out zero-extended in a1 / a2, as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1380, Call1B4198At2A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    g.st64(f.at(0x20), reg64(ctx, 31));
    const uint32_t w1 = g.ldu32(obj + 0x2A8u);
    g.st32(f.at(0), w1);
    const uint32_t w2 = g.ldu32(obj + 0x2A4u);
    g.st32(f.at(0x10), w2);
    setReg(ctx, 8, w2);
    setReg(ctx, 7, obj + 0x2A0u);
    ctx->f[13] = 0.25f;
    setReg(ctx, 4, obj + 0x2ACu);
    setReg(ctx, 3, 0xFFFFFFFFu);
    setReg64(ctx, 3, 0xFFFFFFFFull);
    setReg64(ctx, 5, g.ld32(f.at(0)));
    setReg64(ctx, 6, g.ld32(f.at(0x10)));
    ctx->f[14] = g.ldf(obj + 0x2B0u);
    call(rdram, ctx, runtime, 0x1B4198u);
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
