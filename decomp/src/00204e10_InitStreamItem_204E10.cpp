// 0x204E10 InitStreamItem(item, name, stream): sets up a stream item: its stream (+0x20), a copy of its name
// (+0x1C), and with a stream, its 0x14-byte header, the 16-byte entries (+4 of them, into +0x14) and the data block
// (+0x10 bytes, into +0x18) read in. Stream kinds 1 and 2 read through Call24D518Product and skip from the inner
// stream's (+0xC) position (+0x10), keeping its +0 in +0x24; kind 3 reads straight (RwStreamRead 0x24D518) and
// skips from its own position (+0xC), keeping its +0x10. Then the item is linked at the head of the static item
// list (GetStatic_735570). Returns the list's new count, or the name copy with no stream.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204E10, InitStreamItem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t item = arg(ctx, 0), name = arg(ctx, 1), stream = arg(ctx, 2);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    g.st32(item + 0x20u, stream);
    const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name, 0u}); // DuplicateString
    g.st32(item + 0x1Cu, copy);
    g.st32(item + 0x14u, 0u);
    g.st32(item + 0x18u, 0u);
    if (g.ld32(item + 0x20u) == 0)
        return ret(ctx, copy);

    const uint32_t s = g.ld32(item + 0x20u);
    const int32_t kind = static_cast<int32_t>(g.ld32(s));
    if (kind == 1 || kind == 2)
    {
        const uint32_t inner = g.ld32(s + 0xCu);
        call(rdram, ctx, runtime, 0x205F68u, {s, item, 0x14u, 1u}); // the header
        const uint32_t entries = call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 4u) << 4, 2u});
        g.st32(item + 0x14u, entries);
        call(rdram, ctx, runtime, 0x205F68u, {g.ld32(item + 0x20u), entries, 0x10u, g.ld32(item + 4u)});
        g.st32(item + 0x18u, call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 0x10u), 2u}));
        call(rdram, ctx, runtime, 0x24D880u, {g.ld32(item + 0x20u), g.ld32(item + 0xCu) - g.ld32(inner + 0x10u)}); // StreamSkip
        call(rdram, ctx, runtime, 0x205F68u, {g.ld32(item + 0x20u), g.ld32(item + 0x18u), g.ld32(item + 0x10u), 1u});
        g.st32(item + 0x24u, g.ld32(inner));
    }
    else if (kind == 3)
    {
        call(rdram, ctx, runtime, 0x24D518u, {s, item, 0x14u}); // RwStreamRead: the header
        const uint32_t entries = call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 4u) << 4, 2u});
        g.st32(item + 0x14u, entries);
        call(rdram, ctx, runtime, 0x24D518u, {g.ld32(item + 0x20u), entries, g.ld32(item + 4u) << 4});
        g.st32(item + 0x18u, call(rdram, ctx, runtime, 0x202490u, {g.ld32(item + 0x10u), 2u}));
        const uint32_t s2 = g.ld32(item + 0x20u);
        call(rdram, ctx, runtime, 0x24D880u, {s2, g.ld32(item + 0xCu) - g.ld32(s2 + 0xCu)});
        call(rdram, ctx, runtime, 0x205F68u, {g.ld32(item + 0x20u), g.ld32(item + 0x18u), g.ld32(item + 0x10u), 1u});
        g.st32(item + 0x24u, g.ld32(g.ld32(item + 0x20u) + 0x10u));
    }

    // a link at the head of the static item list: {item, next, prev}
    const uint32_t list = call(rdram, ctx, runtime, 0x2056C8u, {}); // GetStatic_735570
    const uint32_t link = call(rdram, ctx, runtime, 0x202160u, {0xCu});
    g.st32(link, item);
    g.st32(link + 8u, 0u);
    g.st32(link + 4u, g.ld32(list + 4u));
    if (g.ld32(list + 4u) != 0)
        g.st32(g.ld32(list + 4u) + 8u, link);
    if (g.ld32(list + 8u) == 0)
        g.st32(list + 8u, link);
    g.st32(list + 4u, link);
    const uint32_t count = g.ld32(list) + 1u;
    g.st32(list, count);
    ret(ctx, count);
}
