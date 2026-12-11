// 0x22C2A8 FillColorTreeBox22C2A8(node, cell, level, box, value): like 0x22C0A8 for the 16-way colour tree, but a
// cell that lies wholly inside the box (mins at box+0 ... +0xC, maxes at +0x10 ... +0x1C, inclusive) is handed to
// 0x22B9B8(value, value, node) and not walked further; a cell that only overlaps recurses into its 16 children
// while level > 0. Nothing happens for a NULL node or a cell outside the box.
// v0 is left as the game leaves it (the last difference it computed, or the callee's result).
#include "ps2x_decomp.h"
#include <cstring>

PS2X_DECOMP(0x22C2A8, FillColorTreeBox22C2A8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0xD0);
    std::memcpy(mem(rdram, frame.at(0xB0)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[30], 16);
    std::memcpy(mem(rdram, frame.at(0xC0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[23], 16);
    st<uint64_t>(rdram, frame.at(0x30), reg64(ctx, 31));

    const uint32_t node = arg(ctx, 0), cell = arg(ctx, 1), box = arg(ctx, 3);
    const uint32_t level = arg(ctx, 2);
    const int64_t level64 = static_cast<int64_t>(reg64(ctx, 6));
    const uint64_t value = reg64(ctx, 8);
    if (node == 0)
        return retVoid(ctx);

    const uint32_t size = 1u << (level & 31);
    uint32_t lo[4], hi[4], boxMin[4], boxMax[4];
    for (uint32_t i = 0; i < 4; ++i)
    {
        lo[i] = g.ld32(cell + 4u * i);
        hi[i] = lo[i] + size;
        boxMin[i] = g.ld32(box + 4u * i);
        g.st32(frame.at(4u * i), lo[i]);
        g.st32(frame.at(0x10u + 4u * i), hi[i]);
    }
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(hi[i] - boxMin[i]) <= 0)
            return ret(ctx, hi[3] - boxMin[3]);
    for (uint32_t i = 0; i < 4; ++i)
        boxMax[i] = g.ld32(box + 0x10u + 4u * i);
    for (uint32_t i = 0; i < 4; ++i)
        if (static_cast<int32_t>(lo[i] - boxMax[i]) >= 0)
            return ret(ctx, lo[3] - boxMax[3]);

    // wholly inside?
    uint32_t last = lo[3] - boxMin[3];
    bool inside = true;
    for (uint32_t i = 0; i < 4 && inside; ++i)
        inside = static_cast<int32_t>(lo[i] - boxMin[i]) >= 0;
    if (inside)
    {
        last = boxMax[3] - hi[3];
        for (uint32_t i = 0; i < 4 && inside; ++i)
            inside = static_cast<int32_t>(boxMax[i] - hi[i]) >= 0;
    }
    if (inside)
    {
        setReg(ctx, 7, lo[2]);
        setReg64(ctx, 8, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(lo[1]))));
        setReg64(ctx, 9, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(lo[0]))));
        setReg64(ctx, 2, static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(last))));
        setReg64(ctx, 4, value);
        setReg64(ctx, 5, value);
        setReg(ctx, 6, node);
        call(rdram, ctx, runtime, 0x22B9B8u);
        return retVoid(ctx);
    }
    if (level64 <= 0)
        return ret(ctx, last);
    const uint32_t childLevel = level - 1u;
    const uint32_t child = frame.at(0x20);
    for (uint32_t i = 0; i < 16; ++i)
    {
        for (uint32_t c = 0; c < 4; ++c)
            g.st32(child + 4u * c, g.ld32(cell + 4u * c) + (((i >> (3 - c)) & 1u) << (childLevel & 31)));
        setReg64(ctx, 8, value);
        setReg(ctx, 9, g.ld32(child + 0xCu));
        call(rdram, ctx, runtime, 0x22C2A8u, {g.ld32(node + 0x1Cu + 4u * i), child, childLevel, box});
    }
    return ret(ctx, 0);
}
