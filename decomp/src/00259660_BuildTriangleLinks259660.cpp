// 0x259660 BuildTriangleLinks259660(count, pools, edges, triangles): sets up triangle adjacency: an array of count
// triangle-node pointers (RwMalloc, hint 0x30502), a pool of 0x24-byte nodes (pools[0]) and one of 0x10-byte edges
// for count / 2 + 1 (pools[1], both 0x24C310, alignment 4). Each triangle (0x14 bytes, three halfword vertex indices)
// gets a node {+0 index, +4/+8/+0xC its edges a-b, b-c, c-a from 0x259470(pools[1], edges, from, to, index,
// nodes), +0x10/+0x14/+0x18 0, +0x20 byte 0}. Returns the node array.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x259660, BuildTriangleLinks259660, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = arg(ctx, 0), pools = arg(ctx, 1), edges = arg(ctx, 2), triangles = arg(ctx, 3);
    Frame frame(ctx, 0x90);
    const int saved[] = {16, 17, 18, 19, 20, 21, 22, 23};
    const uint32_t at[] = {0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10};
    for (int i = 0; i < 8; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    const uint32_t hint = 0x30502u;
    const uint32_t nodes = call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {count << 2, hint});
    g.st32(pools, call(rdram, ctx, runtime, 0x24C310u, {0x24u, count, 4u, hint}));
    g.st32(pools + 4u, call(rdram, ctx, runtime, 0x24C310u, {0x10u, (count >> 1) + 1u, 4u, hint}));
    uint32_t triangle = triangles, slot = nodes;
    for (uint32_t i = 0; i < count; ++i, triangle += 0x14u, slot += 4u)
    {
        const uint32_t node = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(pools), hint});
        g.st32(slot, node);
        g.st8(node + 0x20u, 0);
        g.st32(g.ld32(slot), i);
        g.st32(g.ld32(slot) + 0x14u, 0);
        g.st32(g.ld32(slot) + 0x10u, 0);
        g.st32(g.ld32(slot) + 0x18u, 0);
        static const uint32_t from[] = {0, 2, 4}, to[] = {2, 4, 0};
        for (uint32_t e = 0; e < 3; ++e)
        {
            const uint32_t edge = call(rdram, ctx, runtime, 0x259470u,
                                       {g.ld32(pools + 4u), edges, g.ld16(triangle + from[e]), g.ld16(triangle + to[e]),
                                        i, nodes});
            g.st32(g.ld32(slot) + 4u + 4u * e, edge);
        }
    }
    return ret(ctx, nodes);
}
