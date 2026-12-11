// 0x24C418 UnlinkAndCall24C358(node): takes the node out of its list (next at +0x1C, prev at +0x20), then
// 0x24C358(node, next, prev); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24C418, UnlinkAndCall24C358, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t node = arg(ctx, 0);
    const uint32_t prev = g.ld32(node + 0x20u);
    g.st32(prev, g.ld32(node + 0x1Cu));
    const uint32_t next = g.ld32(node + 0x1Cu);
    const uint32_t prev2 = g.ld32(node + 0x20u);
    g.st32(next + 4u, prev2);
    setReg64(ctx, 2, reg64(ctx, 4));
    setReg(ctx, 3, prev2);
    setReg(ctx, 5, next);
    setReg(ctx, 6, prev);
    call(rdram, ctx, runtime, 0x24C358u);
    return ret(ctx, 1);
}
