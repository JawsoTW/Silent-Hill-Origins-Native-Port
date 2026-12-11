// 0x290E20 Set0C0From28FC48(obj, x): obj+0xC0 = 0x28FC48(x); returns obj when that is non-zero, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x290E20, Set0C0From28FC48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 5));
    call(rdram, ctx, runtime, 0x28FC48u);
    const uint64_t got = reg64(ctx, 2);
    setReg64(ctx, 3, got);
    g.st32(obj + 0xC0u, static_cast<uint32_t>(got));
    return ret(ctx, got != 0 ? obj : 0u);
}
