// 0x29FD98 NewNodeWithValue(a, value): node = 0x29F9D0(a, 1); node->word_14 = value; node->word_10 = 1. Returns node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29FD98, NewNodeWithValue, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t value = arg(ctx, 1);
    const uint32_t node = call(rdram, ctx, runtime, 0x29F9D0u, {arg(ctx, 0), 1});
    g.st32(node + 0x14u, value);
    g.st32(node + 0x10u, 1);
    ctx->pc = reg(ctx, 31);
}
