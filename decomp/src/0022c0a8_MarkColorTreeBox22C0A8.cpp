// 0x22C0A8 MarkColorTreeBox22C0A8(node, cell, level, box, value): walks a 16-way colour tree (4 channels, one bit
// each per level). The cell (4 ints at cell) spans 1 << level in every channel. If node is NULL, or the cell does
// not overlap the box (mins at box+0 ... +0xC, maxes at +0x10 ... +0x1C, compared strictly), nothing happens;
// on overlap a leaf (level 0) gets value in its byte at +0x18, and any other node recurses into its 16 children
// (+0x1C, child i takes the half cell picked by bits 3, 2, 1, 0 of i for channels 0 ... 3).
// v0 is left as the game leaves it (the last value it computed).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22C0A8, MarkColorTreeBox22C0A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));

    const uint32_t node = arg(ctx, 0), cell = arg(ctx, 1), box = arg(ctx, 3);
    const uint32_t level = arg(ctx, 2);
    const uint64_t value = reg64(ctx, 8);
    const bool leaf = reg64(ctx, 6) == 0;
    if (node == 0)
        return retVoid(ctx);

    const uint32_t size = 1u << (level & 31);
    uint32_t lo[4], hi[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        lo[i] = g.ld32(cell + 4u * i);
        hi[i] = lo[i] + size;
        g.st32(frame.at(4u * i), lo[i]);
        g.st32(frame.at(0x10u + 4u * i), hi[i]);
    }
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(hi[i] - g.ld32(box + 4u * i)) <= 0)
            return ret(ctx, hi[3]);
    const uint32_t boxMax0 = g.ld32(box + 0x10u);
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(lo[i] - g.ld32(box + 0x10u + 4u * i)) >= 0)
            return ret(ctx, boxMax0);
    if (leaf)
    {
        g.st8(node + 0x18u, static_cast<uint8_t>(value));
        return ret(ctx, boxMax0);
    }
    const uint32_t childLevel = level - 1u;
    const uint32_t child = frame.at(0x20);
    for (uint32_t i = 0; i < 16; ++i)
    {
        for (uint32_t c = 0; c < 4; ++c)
            g.st32(child + 4u * c, g.ld32(cell + 4u * c) + (((i >> (3 - c)) & 1u) << (childLevel & 31)));
        setReg64(ctx, 8, value);
        setReg(ctx, 9, g.ld32(child + 0xCu));
        call(rdram, ctx, runtime, 0x22C0A8u, {g.ld32(node + 0x1Cu + 4u * i), child, childLevel, box});
    }
    return ret(ctx, 0);
}
