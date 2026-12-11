// 0x250250 CreateEntryTable250250(count, values, keys, flags, extra): takes a header off the free list at 0x6B41A4
// (hint 0x3011E) and fills it: +0 flags, +4 count, +0x14 0, +0x18 itself, +0x20 0x276380(count, extra). Unless
// flags bit 1 is set it also allocates count * 64 + 15 bytes (+0xC the block, +8 it rounded up to 16). +0x10 gets
// count 16-byte entries: +0 keys[i] (when keys is given), +4 i, +8 values[i] (when values is given), +0xC 0.
// The header is not checked for NULL, as in the game.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x250250, CreateEntryTable250250, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int32_t count = static_cast<int32_t>(arg(ctx, 0));
    const uint32_t values = arg(ctx, 1), keys = arg(ctx, 2), flags = arg(ctx, 3), extra = arg(ctx, 4);
    const uint32_t hint = 0x3011Eu;
    const uint32_t table =
        call(rdram, ctx, runtime, g.ld32(rw_engine::kFreeListAlloc), {g.ld32(0x6B41A4u), hint});
    g.st32(table + 0x20u, call(rdram, ctx, runtime, 0x276380u, {static_cast<uint32_t>(count), extra}));
    g.st32(table + 0x00u, flags);
    g.st32(table + 0x04u, static_cast<uint32_t>(count));
    g.st32(table + 0x14u, 0);
    if ((flags & 2u) == 0)
    {
        const uint32_t block =
            call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {(static_cast<uint32_t>(count) << 6) | 0xFu, hint});
        g.st32(table + 0x0Cu, block);
        g.st32(table + 0x08u, (block + 0xFu) & 0xFFFFFFF0u);
    }
    else
    {
        g.st32(table + 0x08u, 0);
        g.st32(table + 0x0Cu, 0);
    }
    g.st32(table + 0x10u,
           call(rdram, ctx, runtime, g.ld32(rw_engine::kMalloc), {static_cast<uint32_t>(count) << 4, hint}));
    for (int32_t i = 0; i < count; ++i)
    {
        const uint32_t at = 16u * static_cast<uint32_t>(i);
        g.st32(g.ld32(table + 0x10u) + at + 0xCu, 0);
        if (keys != 0)
            g.st32(g.ld32(table + 0x10u) + at, g.ld32(keys + 4u * i));
        g.st32(g.ld32(table + 0x10u) + at + 4u, static_cast<uint32_t>(i));
        if (values != 0)
            g.st32(g.ld32(table + 0x10u) + at + 8u, g.ld32(values + 4u * i));
    }
    g.st32(table + 0x18u, table);
    return ret(ctx, table);
}
