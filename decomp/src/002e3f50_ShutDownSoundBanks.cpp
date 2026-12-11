// 0x2E3F50 ShutDownSoundBanks(): marks the shutdown (gp-0x6F94 = 1), empties the bank list 0x708388 (0x2E37C0) and
// frees the three pools 0x708360 / 0x708338 / 0x708310 (0x2E0B40), then clears gp-0x73BC. v0 is what the last
// call left. 0x10-byte frame: ra +0. Reached only through a pointer; its funcs2 entry 0x2E3F30 starts with eight
// dead instructions of the functions before.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E3F50, ShutDownSoundBanks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x10);
    const uint32_t sp = f.at(0);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t gp = reg(ctx, 28);
    setReg(ctx, 2, 1);
    g.st32(gp - 0x6F94u, 1);
    setReg(ctx, 4, 0x708388u);
    call(rdram, ctx, runtime, 0x2E37C0u);
    for (const uint32_t pool : {0x708360u, 0x708338u, 0x708310u})
    {
        setReg(ctx, 4, pool);
        call(rdram, ctx, runtime, 0x2E0B40u);
    }
    g.st32(gp - 0x73BCu, 0);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
