// 0x18D538 FindOrAddNamed_18D538(table, name): looks for an entry with name's hash (IdHash (0x197100)(name, -1), 0
// without a name) at +0x24 and the same name (StrEqualNoCase (0x1971A0)) in the list table+0xB0 {count, head, tail;
// nodes {entry, next, prev}}. A found entry gets its use count +0x30 raised. Otherwise it makes a 0x34-byte entry
// (func_2023C0 (0x2023C0)(0x34, 2)), copies a non-empty name into it (TerminateThenHook731098 (0x206E68)(entry,
// name, 0x21)) and hashes it into +0x24, formats the file name into a stack buffer with the hook 0x73108C (fmt
// 0x699448), loads it with table+0xC0 = entry (LoadEntryContents (0x1FE088)(buf, 0), CreateFromEntry (0x1FDFC0)
// (buf, 0, 0, 0, 0, 0) -> entry+0x28), appends a node (func_202160 (0x202160)(12)), and counts the entry and table
// up. v0 = the entry's +0x2C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18D538, FindOrAddNamed_18D538, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t table = arg(ctx, 0), name = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t buffer = frame.at(0);
    const uint32_t hash = name != 0 ? call(rdram, ctx, runtime, 0x197100u, {name, 0xFFFFFFFFu}) : 0;
    const uint32_t list = table + 0xB0;
    uint32_t found = 0;
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != g.ld32(entry + 0x24))
            continue;
        if (call(rdram, ctx, runtime, 0x1971A0u, {entry, name}) != 0)
        {
            found = entry;
            break;
        }
    }
    if (found != 0)
    {
        const uint32_t uses = g.ld32(found + 0x30) + 1;
        const uint32_t result = g.ld32(found + 0x2C);
        g.st32(found + 0x30, uses);
        return ret(ctx, result);
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x34, 2});
    g.st32(entry + 0x24, 0);
    g.st32(entry + 0x28, 0);
    g.st32(entry + 0x2C, 0);
    g.st32(entry + 0x30, 0);
    if (name != 0 && g.ld8(name) != 0)
    {
        call(rdram, ctx, runtime, 0x206E68u, {entry, name, 0x21});
        g.st32(entry + 0x24, call(rdram, ctx, runtime, 0x197100u, {entry, 0xFFFFFFFFu}));
    }
    const uint32_t format = g.ld32(0x73108Cu);
    setReg(ctx, 2, format);
    setReg(ctx, 3, 0x730000u);
    call(rdram, ctx, runtime, format, {buffer, 0x699448u, name});
    g.st32(table + 0xC0, entry);
    call(rdram, ctx, runtime, 0x1FE088u, {buffer, 0});
    const uint32_t made = call(rdram, ctx, runtime, 0x1FDFC0u, {buffer, 0, 0, 0, 0, 0});
    g.st32(table + 0xC0, 0);
    g.st32(entry + 0x28, made);
    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {12});
    const uint32_t tail = g.ld32(list + 8);
    g.st32(node + 0, entry);
    g.st32(node + 8, tail);
    g.st32(node + 4, 0);
    if (tail != 0)
        g.st32(tail + 4, node);
    if (g.ld32(list + 4) == 0)
        g.st32(list + 4, node);
    g.st32(list + 8, node);
    const uint32_t uses = g.ld32(entry + 0x30) + 1;
    const uint32_t count = g.ld32(table + 0xB0) + 1;
    const uint32_t result = g.ld32(entry + 0x2C);
    g.st32(entry + 0x30, uses);
    g.st32(table + 0xB0, count);
    ret(ctx, result);
}
