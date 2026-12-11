// 0x2B6850 CreateCellGrid (pool, owner, n, bounds, scale f12): takes 0xC020 bytes from the bump pool (+8) and lays out a grid workspace in
// it: the bounds (two 12-byte corners) at +0x7FE0 / +0x7FF0, owner at +0xC010, n at +0x801C, a free list of 0x197 20-byte
// nodes at +0x9830 (each holding the next index, from 2; the last 0x3FF), a free list of 0x3FE 4-byte slots at +0x8820 (next
// index from 1; the last 0x3FF), a sentinel at +0x9818-+0x982F, n cleared halfwords at +0xB810, +0xC00E = 1, scale at +0xC014
// and +0xC018 = 0. Returns the workspace
#include "decomp_d.h"

PS2X_DECOMP(0x2B6850, CreateCellGrid, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pool = arg(ctx, 0), owner = arg(ctx, 1), n = arg(ctx, 2), bounds = arg(ctx, 3);
    const uint32_t b = g.ld32(pool + 8);
    g.st32(pool + 8, b + 0xC020);
    g.stu64(b + 0x7FF0, g.ldu64(bounds + 0x10));
    g.st32(b + 0x7FF8, g.ld32(bounds + 0x18));
    g.stu64(b + 0x7FE0, g.ldu64(bounds));
    g.st32(b + 0x7FE8, g.ld32(bounds + 8));
    g.st32(b + 0xC010, owner);
    g.st32(b + 0x801C, n);
    uint32_t index = 2;
    for (uint32_t node = b + 0x9830;; node += 0x14) // 20-byte nodes, each naming the next
    {
        g.st32(node, index);
        if (index++ >= 0x198)
            break;
    }
    g.st16(b + 0xC00E, 1);
    g.st32(b + 0x8000 + 0x198 * 0x14 + 0x181C, 0x3FF); // the last node ends the list
    index = 1;
    for (uint32_t slot = b + 0x8820;; slot += 4) // 4-byte slots, each naming the next
    {
        g.st16(slot, static_cast<uint16_t>(index));
        if (index++ >= 0x3FE)
            break;
    }
    g.st16(b + 0x8000 + 0x3FE * 4 + 0x820, 0x3FF);
    g.st32(b + 0x981C, 0x3FF);
    g.st16(b + 0x981A, 0);
    for (uint32_t at : {0x9820u, 0x982Eu, 0x9822u, 0x9824u, 0x9826u, 0x9828u, 0x982Au, 0x982Cu})
        g.st16(b + at, 0x83FF);
    if (n != 0)
    {
        // the game's loop is unrolled by four: the remainder first (one when n is negative), then groups of four
        const uint32_t first = static_cast<int32_t>(n) <= 0 ? 1u : (n & 3);
        uint32_t i = 0;
        for (; i < first; ++i)
            g.st16(b + 0xB810 + i * 2, 0);
        for (; i < n; i += 4)
            for (uint32_t k = 0; k < 4; ++k)
                g.st16(b + 0xB810 + (i + k) * 2, 0);
    }
    uint32_t scale;
    std::memcpy(&scale, &ctx->f[12], 4);
    g.st32(b + 0xC014, scale);
    g.st32(b + 0xC018, 0);
    ret(ctx, b);
}
