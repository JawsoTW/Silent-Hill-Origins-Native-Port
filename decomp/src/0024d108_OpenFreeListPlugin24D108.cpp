// 0x24D108 OpenFreeListPlugin24D108(instance, offset): an engine plugin's open callback. Keeps its offset in the engine instance at
// 0x6B3F70, creates its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: entries of 0x24 bytes, the count per
// block at gp - 0x7AB8, alignment 4, gp - 0x7AB4 blocks preallocated in the space at 0x7041F8, flags 0x40404) and stores it
// at the engine instance (0x730FC8) + that offset. With a list it counts the open (+1 at 0x6B3F74) and returns
// instance; else 0.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24D108, OpenFreeListPlugin24D108, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    std::memcpy(&rdram[frame.at(0x10)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    const uint64_t instance = reg64(ctx, 4);
    g.st32(0x6B3F70u, reg(ctx, 5));
    setReg64(ctx, 16, instance); // s0 (the callee saves it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x24u, g.ld32(gp - 0x7AB8u), 4u, g.ld32(gp - 0x7AB4u), 0x7041F8u, 0x40404u});
    g.st32(0x730FC8u + g.ld32(0x6B3F70u), list);
    uint64_t result = 0;
    if (list != 0)
    {
        g.st32(0x6B3F74u, g.ld32(0x6B3F74u) + 1u);
        result = instance;
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x10)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
