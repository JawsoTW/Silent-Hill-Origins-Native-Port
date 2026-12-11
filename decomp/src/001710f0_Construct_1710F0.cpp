// 0x1710F0 Construct_1710F0(obj): base constructor Construct_1719C8 (0x1719C8)(obj), vtables +0x3C = 0x695448 and
// +0x34 = 0x695468, +0x120 = 1, +0x124 = -1, +0x128 = 0, then memset (0x3124F4) of 0x28 bytes at +0x12C and 0xC bytes
// at +0x158; returns obj
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1710F0, Construct_1710F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(objWhole);
    call(rdram, ctx, runtime, 0x1719C8u);
    g.st32(obj + 0x128, 0);
    g.st32(obj + 0x3C, 0x695448u);
    g.st32(obj + 0x120, 1);
    g.st32(obj + 0x124, 0xFFFFFFFFu);
    g.st32(obj + 0x34, 0x695468u);
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x12C, 0, 0x28});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x158, 0, 0xC});
    setReg64(ctx, 2, objWhole);
    retVoid(ctx);
}
