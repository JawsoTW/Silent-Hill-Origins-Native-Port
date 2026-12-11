// 0x276668 CreateFreeList706C(x) (reached through a pointer; its funcs2 entry 0x276660 starts with a dead epilogue):
// makes the free list at gp - 0x706C: RwFreeListCreateAndPreallocateSpace (0x24C338) of 0x18-byte entries, the
// entry count at gp - 0x7848 and the preallocation at gp - 0x7844, alignment 4, list 0x705640, hint 0x4001B.
// Returns x, or 0 when no list was made.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276668, CreateFreeList706C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0), gp = reg(ctx, 28);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x18u, g.ld32(gp - 0x7848u), 4u, g.ld32(gp - 0x7844u), 0x705640u, 0x4001Bu});
    g.st32(gp - 0x706Cu, list);
    return ret(ctx, list != 0 ? x : 0u);
}
