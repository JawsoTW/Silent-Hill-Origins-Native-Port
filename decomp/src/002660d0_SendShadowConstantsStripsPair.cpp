// 0x2660D0 SendShadowConstantsStripsPair(a0, pair): 0x265CE0(pair[0], pair[1]) (v0 = pair on the way in) and returns what it returns. 0x10-byte frame: ra +0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2660D0, SendShadowConstantsStripsPair, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    g.st64(sp, reg64(ctx, 31));
    setReg64(ctx, 2, reg64(ctx, 5));
    setReg(ctx, 5, g.ld32(reg(ctx, 2) + 4u));
    setReg(ctx, 4, g.ld32(reg(ctx, 2)));
    call(rdram, ctx, runtime, 0x265CE0u);
    setReg64(ctx, 31, g.ld64(sp));
    retVoid(ctx);
}
