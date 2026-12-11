// 0x283018 ReleaseRef67E6E0(x): counts down the users at 0x67E700 (0x67E6E0 + 0x20); at 0 runs 0x2839A0(), unlinks
// the entry at +0x18 (0x24C418) and frees the block at +0x10 (memoryFuncs rwfree), clearing both; returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x283018, ReleaseRef67E6E0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kBlock = 0x67E6E0u;
    const uint32_t x = arg(ctx, 0);
    const uint32_t count = g.ld32(kBlock + 0x20u) - 1u;
    g.st32(kBlock + 0x20u, count);
    setReg(ctx, 3, 0x680000u);
    setReg(ctx, 2, count);
    if (count == 0)
    {
        call(rdram, ctx, runtime, 0x2839A0u);
        call(rdram, ctx, runtime, 0x24C418u, {g.ld32(kBlock + 0x18u)});
        g.st32(kBlock + 0x18u, 0);
        const uint32_t fn = g.ld32(rw_engine::kFree);
        setReg(ctx, 3, 0x730000u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn, {g.ld32(kBlock + 0x10u)});
        g.st32(kBlock + 0x10u, 0);
    }
    return ret(ctx, x);
}
