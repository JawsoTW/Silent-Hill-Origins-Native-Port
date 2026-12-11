// 0x24EFB0 OpenFreeListPlugin24EFB0(instance, offset): an engine plugin's open callback. Keeps its offset in the engine instance at
// 0x6B3F88, creates its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: entries of 0x21 bytes, the count per
// block at gp - 0x7A88, alignment 4, gp - 0x7A84 blocks preallocated in the space at 0x704248, flags 0x40412) and stores it
// at the engine instance (0x730FC8) + that offset. With a list it counts the open (+1 at 0x6B3F8C) and returns
// instance; else 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24EFB0, OpenFreeListPlugin24EFB0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint64_t instance = reg64(ctx, 4);
    g.st32(0x6B3F88u, reg(ctx, 5));
    setReg64(ctx, 16, instance); // s0 (the callee saves it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x21u, g.ld32(gp - 0x7A88u), 4u, g.ld32(gp - 0x7A84u), 0x704248u, 0x40412u});
    g.st32(0x730FC8u + g.ld32(0x6B3F88u), list);
    uint64_t result = 0;
    if (list != 0)
    {
        g.st32(0x6B3F8Cu, g.ld32(0x6B3F8Cu) + 1u);
        result = instance;
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
