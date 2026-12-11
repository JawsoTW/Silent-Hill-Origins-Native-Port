// 0x2E34B8 StartSoundStreams(): runs 0x2E34F8 and returns 1. 0x10-byte frame: ra +0. Reached only through a pointer;
// its funcs2 entry 0x2E34A8 starts with four dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E34B8, StartSoundStreams, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    call(rdram, ctx, runtime, 0x2E34F8u);
    setReg(ctx, 2, 1);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
