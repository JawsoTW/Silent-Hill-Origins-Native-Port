// 0x18D858 FindOrAddNamed_18D858(unused, list, name, name2, create, atFront): looks the pair (name, name2) up in the list
// (count, head, tail; node {entry, next, prev}): an entry matches by IdHash (0x197100)(name, -1) against entry+0x24 and
// StrEqualNoCase (0x1971A0)(name, entry), and, when name2 is set, by its hash against entry+0x4C and
// StrEqualNoCase(name2, entry+0x28). When it is missing and create is set, allocates a 0x6C-byte entry (func_2023C0
// (0x2023C0)(0x6C, 2)) with +0x50 = 6, +0x54 = 0x12 and +0x58..+0x68 cleared, copies in the names (TerminateThenHook731098
// (0x206E68)(dst, name, 0x21), an empty string for a missing one) with their hashes, and links it in a new 12-byte node
// (func_202160 (0x202160)(0xC)) at the front (atFront) or the back. v0 = the entry (0 when none).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18D858, FindOrAddNamed_18D858, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 1);
    const uint32_t name = arg(ctx, 2);
    const uint32_t name2 = arg(ctx, 3);
    const uint32_t create = arg(ctx, 4);
    const uint32_t atFront = arg(ctx, 5);
    const Frame frame(ctx, 0xB0);
    g.st32(frame.at(0), atFront);
    const auto hashOf = [&](uint32_t text) { return call(rdram, ctx, runtime, 0x197100u, {text, 0xFFFFFFFFu}); };
    const uint32_t hash = name != 0 ? hashOf(name) : 0;
    const uint32_t hash2 = name2 != 0 ? hashOf(name2) : 0;

    uint32_t found = 0;
    for (uint32_t node = g.ld32(list + 4); node != 0; node = g.ld32(node + 4))
    {
        const uint32_t entry = g.ld32(node);
        if (hash != g.ld32(entry + 0x24) || call(rdram, ctx, runtime, 0x1971A0u, {name, entry}) == 0)
            continue;
        bool second = true;
        if (name2 != 0)
        {
            const uint32_t e = g.ld32(node);
            second = hash2 == g.ld32(e + 0x4C) && call(rdram, ctx, runtime, 0x1971A0u, {name2, e + 0x28}) != 0;
        }
        if (second)
        {
            found = g.ld32(node);
            break;
        }
    }
    if (create == 0 || found != 0)
        return ret(ctx, found);

    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x6C, 2});
    g.st32(entry + 0x54, 0x12);
    g.st32(entry + 0x50, 6);
    g.st32(entry + 0x24, 0);
    g.st32(entry + 0x4C, 0);
    for (uint32_t off : {0x58u, 0x5Cu, 0x60u, 0x64u, 0x68u})
        g.st32(entry + off, 0);
    // a name and its hash, or an empty string
    const auto copyName = [&](uint32_t dst, uint32_t text, uint32_t hashAt) {
        if (text != 0 && int8_t(g.ld8(text)) != 0)
        {
            call(rdram, ctx, runtime, 0x206E68u, {dst, text, 0x21});
            g.st32(hashAt, hashOf(dst));
        }
        else
            g.st8(dst, 0);
    };
    copyName(entry, name, entry + 0x24);
    copyName(entry + 0x28, name2, entry + 0x4C);

    const uint32_t node = call(rdram, ctx, runtime, 0x202160u, {0xC});
    g.st32(node, entry);
    if (g.ld32(frame.at(0)) != 0)
    {
        const uint32_t head = g.ld32(list + 4);
        g.st32(node + 8, 0);
        g.st32(node + 4, head);
        if (head != 0)
            g.st32(head + 8, node);
        if (g.ld32(list + 8) == 0)
            g.st32(list + 8, node);
        const uint32_t count = g.ld32(list);
        g.st32(list + 4, node);
        g.st32(list, count + 1);
    }
    else
    {
        const uint32_t tail = g.ld32(list + 8);
        g.st32(node + 8, tail);
        g.st32(node + 4, 0);
        if (tail != 0)
            g.st32(tail + 4, node);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, node);
        const uint32_t count = g.ld32(list);
        g.st32(list + 8, node);
        g.st32(list, count + 1);
    }
    ret(ctx, entry);
}
