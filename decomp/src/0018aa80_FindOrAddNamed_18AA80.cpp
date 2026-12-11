// 0x18AA80 FindOrAddNamed_18AA80(table, name, create): v0 = 0 without a name. Looks for an entry with name's hash
// (IdHash (0x197100)(name, -1)) at +0x20 and the same name (StrEqualNoCase (0x1971A0)(name, entry)) in the list
// table+0x28 {count, head, tail; nodes {entry, next, prev}} and returns it. If there is none and create is set it
// makes a 0x34-byte entry (func_2023C0 (0x2023C0)(0x34, 2)): an empty list at +0x24 with the vtable +0x30 =
// 0x698EA8, the name area +0..+0x1F cleared (memset (0x3124F4)), appends a node for it (func_202160 (0x202160)(12)),
// counts the table up, copies the name (TerminateThenHook731098 (0x206E68)(entry, name, 0x20)), hashes it into +0x20
// and empties the entry's own list (unlink + OperatorDelete (0x2022E0) each node). v0 = the entry (0 when not found
// and not created).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18AA80, FindOrAddNamed_18AA80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), name = arg(ctx, 1), create = arg(ctx, 2);
    const Frame frame(ctx, 0x70);
    if (name == 0)
        return ret(ctx, 0);
    const uint32_t hash = call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu});
    for (uint32_t node = g.ld32(table + 0x2C); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash == g.ld32(entry + 0x20) && call(rdram, ctx, runtime, 0x1971A0u, {name, entry}) != 0)
            return ret(ctx, entry);
    }
    if (create == 0)
        return ret(ctx, 0);
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x34, 2});
    const uint32_t own = entry + 0x24; // the entry's list {count, head, tail}
    g.st32(entry + 0x20, 0);
    g.st32(own + 0xC, 0x698EA8u);
    g.st32(entry + 0x24, 0);
    g.st32(own + 4, 0);
    g.st32(own + 8, 0);
    call(rdram, ctx, runtime, 0x3124F4u, {entry, 0, 0x20});
    const uint32_t list = table + 0x28;
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {12});
    g.st32(node + 0, entry);
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node + 4, 0);
    g.st32(node + 8, tail);
    const uint32_t last = g.ld32(list + 8);
    if (last != 0)
        g.st32(last + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    g.st32(table + 0x28, g.ld32(table + 0x28) + 1);
    call(rdram, ctx, runtime, 0x206E68u, {entry, name, 0x20});
    g.st32(entry + 0x20, call(rdram, ctx, runtime, 0x197100u, {entry, 0xFFFFFFFFu}));
    while (g.ld32(own + 4) != 0)
    {
        const uint32_t first = g.ld32(own + 4);
        const uint32_t prev = g.ld32(first + 8);
        const uint32_t next = g.ld32(first + 4);
        if (prev == 0)
            g.st32(own + 4, next);
        else
            g.st32(prev + 4, next);
        const uint32_t after = g.ld32(first + 4);
        const uint32_t before = g.ld32(first + 8);
        if (after == 0)
            g.st32(own + 8, before);
        else
            g.st32(after + 8, before);
        call(rdram, ctx, runtime, 0x2022E0u, {first});
        g.st32(own, g.ld32(own) - 1);
    }
    ret(ctx, entry);
}
