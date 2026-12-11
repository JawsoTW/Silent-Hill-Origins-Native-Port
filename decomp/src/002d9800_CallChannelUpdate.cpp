// 0x2D9800 CallChannelUpdate(...): passes its arguments straight on to 0x2D8D40 and returns what that returns.
// 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2D97B0 starts with twenty dead
// instructions (epilogue pieces of the functions before).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2D9800, CallChannelUpdate, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    call(rdram, ctx, runtime, 0x2D8D40u);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
