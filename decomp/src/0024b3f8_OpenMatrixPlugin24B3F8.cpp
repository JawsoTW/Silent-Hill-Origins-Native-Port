// 0x24B3F8 OpenMatrixPlugin24B3F8(instance, offset): an engine plugin's open callback. Keeps its offset at
// 0x6B3F60 and creates its free list (0x24C338 RwFreeListCreateAndPreallocateSpace: 0x40-byte entries, the count
// per block at gp - 0x7AD0, alignment 0x10, gp - 0x7ACC blocks preallocated in the space at 0x7041A8, flags
// 0x4000D) at the engine instance (0x730FC8) + offset. Without a list it returns 0. Else it sets up the slot:
// 0x24B0E8(0x20000), 0x24B0B8(0) and 0x24B4F0 with the 12-byte vector copied from 0x6AB790; counts the open
// (0x6B3F64) and returns instance.
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x24B3F8, OpenMatrixPlugin24B3F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x30);
    std::memcpy(&rdram[frame.at(0x20)], &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const uint32_t gp = reg(ctx, 28);
    uint64_t instance = reg64(ctx, 4);
    g.st32(0x6B3F60u, reg(ctx, 5));
    setReg64(ctx, 16, instance); // s0 (callees save it)
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x40u, g.ld32(gp - 0x7AD0u), 0x10u, g.ld32(gp - 0x7ACCu), 0x7041A8u, 0x4000Du});
    g.st32(0x730FC8u + g.ld32(0x6B3F60u), list);
    if (list == 0)
        instance = 0;
    else
    {
        const uint32_t from = 0x6AB790u, vec = frame.at(0);
        const uint64_t xy = g.ldu64(from);
        const uint32_t z = g.ld32(from + 8u);
        g.stu64(vec, xy);
        g.st32(vec + 8u, z);
        setReg64(ctx, 5, sext(z));
        setReg64(ctx, 7, from);
        call(rdram, ctx, runtime, 0x24B0E8u, {0x20000u});
        call(rdram, ctx, runtime, 0x24B0B8u, {0u});
        call(rdram, ctx, runtime, 0x24B4F0u, {vec});
        g.st32(0x6B3F64u, g.ld32(0x6B3F64u) + 1u);
    }
    std::memcpy(&ctx->r[16], &rdram[frame.at(0x20)], 16);
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0x10)));
    setReg64(ctx, 2, instance);
    ctx->pc = reg(ctx, 31);
}
