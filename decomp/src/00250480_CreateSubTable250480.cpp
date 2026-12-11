// 0x250480 CreateSubTable250480(table, index, flags, extra): makes a view of one entry of an entry table (see
// 0x250250): a header off the free list at 0x6B41A4 (hint 0x3011E) with +0 flags | 1, +4 the number of entries
// the entry spans (entry bit 1 opens a nested group, bit 0 closes one), +0x20 0x276590(table+0x20, index, span,
// extra), +0x1C the index of the entry's parent (worked out with a stack of open groups on the game's own frame;
// -1 for none), +0x14 the entry's +0xC, +0xC 0, +8 table+8's block + index * 64, +0x10 the entry, +0x18 the table.
#include "ps2x_decomp.h"
#include "rw_engine.h"
#include <cstring>

PS2X_DECOMP(0x250480, CreateSubTable250480, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), index = arg(ctx, 1), flags = arg(ctx, 2), extra = arg(ctx, 3);
    Frame frame(ctx, 0x110);
    const int saved[] = {17, 18, 19, 21, 16, 20, 22, 23};
    const uint32_t at[] = {0xF0, 0xE0, 0xD0, 0xB0, 0x100, 0xC0, 0xA0, 0x90};
    for (int i = 0; i < 8; ++i)
        std::memcpy(mem(rdram, frame.at(at[i])), &ctx->r[saved[i]], 16);
    st<uint64_t>(rdram, frame.at(0x80), reg64(ctx, 31));
    const uint32_t offset = index << 4;
    uint32_t entry = g.ld32(table + 0x10u) + offset;
    uint32_t open = (g.ld32(entry + 8u) & 1u) == 0 ? 1u : 0u, span = 1;
    entry += 0x10u;
    while (open != 0)
    {
        const uint32_t bits = g.ld32(entry + 8u);
        ++span;
        if (bits & 2u)
            ++open;
        open -= bits & 1u;
        entry += 0x10u;
    }
    setReg(ctx, 7, 0); // a3: the group counter, back at 0
    const uint32_t view = call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(0x6B41A4u), 0x3011Eu});
    g.st32(view, flags | 1u);
    g.st32(view + 4u, span);
    g.st32(view + 0x20u, call(rdram, ctx, runtime, 0x276590u, {g.ld32(table + 0x20u), index, span, extra}));
    if (index == 0)
        g.st32(view + 0x1Cu, 0xFFFFFFFFu);
    else
    {
        uint32_t top = frame.at(0), parent = 0xFFFFFFFFu;
        for (int32_t j = 0; j < static_cast<int32_t>(index); ++j)
        {
            if (g.ld32(g.ld32(table + 0x10u) + 16u * j + 8u) & 2u)
            {
                g.st32(top, parent);
                top += 4u;
            }
            parent = static_cast<uint32_t>(j);
            if (g.ld32(g.ld32(table + 0x10u) + 16u * j + 8u) & 1u)
            {
                top -= 4u;
                parent = g.ld32(top);
            }
        }
        g.st32(view + 0x1Cu, parent);
    }
    g.st32(view + 0x14u, g.ld32(offset + g.ld32(table + 0x10u) + 0xCu));
    g.st32(view + 0xCu, 0);
    g.st32(view + 8u, g.ld32(table + 8u) + (index << 6));
    g.st32(view + 0x18u, table);
    g.st32(view + 0x10u, g.ld32(table + 0x10u) + offset);
    return ret(ctx, view);
}
