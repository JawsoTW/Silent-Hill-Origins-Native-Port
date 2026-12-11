// 0x179FF8 Setup_179FF8(obj, name, arg, flag, desc, start, pair): fills a command list (obj+0x14: count, head +4,
// tail +8; entries {next, prev, kind +8, name +0xC, name2 +0x10, a +0x14, b +0x18}). Releases the ref 0x6CBDD8
// when live (NotifyAndRelease), keeps desc+0x10 at obj+0x34 (and calls 0x10D908(0x3382F0's word, 0, 1, 1) when it
// is set) and sets obj+0xC4 = -1. If a kind 8 entry with the same name (no name, no kept name, or the compare
// hook 0x7310B0 says 0) is already there, returns 0. Otherwise it adds the start entry (AddEntry_17B168), a kind 0xC
// entry (a = 2), a kind 0xD entry with the pair's two names (a = 4, when the pair has a first name), kinds 5, 6, 0xB
// (with the flag) and, for a name, either kind 0xB "..." (0x696E88, with the flag) or kind 9 with the name of
// obj+0xC (GetField8Then4) when it differs, then kinds 1, 2 (name, that name), 3 and 8 (name, arg). With a pair it
// adds a kind 0xC entry (b = 1); then kind 0x10, then kind 0xB (0x696E98), a kind 0x11 entry, desc (AddEntry_17B168)
// and kind 0xA. Returns the kind 8 entry (0 without a name).
// The callees hash every argument register, so the registers the game leaves set are mirrored.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179FF8, Setup_179FF8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), name = arg(ctx, 1), start = arg(ctx, 5), pair = arg(ctx, 6);
    const Frame frame(ctx, 0xC0);
    const uint32_t box = frame.at(0), spill = frame.at(0x10);
    g.st32(spill, arg(ctx, 2));
    g.st32(spill + 4, arg(ctx, 3));
    g.st32(spill + 8, arg(ctx, 4));
    const auto argWord = [&]() { return g.ld32(spill); };
    const auto flag = [&]() { return g.ld32(spill + 4); };
    const auto desc = [&]() { return g.ld32(spill + 8); };
    const uint32_t list = obj + 0x14;
    const auto findOrAdd = [&](uint32_t key, uint32_t name1, uint32_t name2) {
        return call(rdram, ctx, runtime, 0x179B20u, {obj, key, name1, name2, 0, 0}); // FindOrAdd_179B20
    };
    // a new entry (0x2023C0(0x1C, 2)) at the tail of the list; `bFirst` is the store order of a / b
    const auto addEntry = [&](uint32_t kind, uint32_t name1, uint32_t name2, uint32_t a, uint32_t b, bool bFirst) {
        const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
        g.st32(entry + 8, kind);
        g.st32(entry, 0);
        g.st32(entry + 4, 0);
        g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u, {name1, 0})); // DuplicateString
        const uint32_t copy = call(rdram, ctx, runtime, 0x206D58u, {name2, 0});
        const uint32_t tail = g.ld32(list + 8);
        g.st32(entry + 0x10, copy);
        if (bFirst)
        {
            g.st32(entry + 0x18, b);
            g.st32(entry + 0x14, a);
        }
        else
        {
            g.st32(entry + 0x14, a);
            g.st32(entry + 0x18, b);
        }
        g.st32(entry + 4, tail);
        g.st32(entry, 0);
        if (tail != 0)
            g.st32(tail, entry);
        if (g.ld32(list + 4) == 0)
            g.st32(list + 4, entry);
        g.st32(list + 8, entry);
        g.st32(list, g.ld32(list) + 1);
        call(rdram, ctx, runtime, 0x192468u, {0}); // SetGlobal338B30_192468
    };

    const uint32_t ref = g.ld32(0x6CBDD8u);
    setReg(ctx, 11, ref); // t3, seen by the callees
    if (ref != g.ld32(0x701A70u) && g.ld32(ref) != 0)
    {
        g.st32(box, ref);
        g.st32(box + 4, 0);
        call(rdram, ctx, runtime, 0x1FF460u, {box}); // NotifyAndRelease
    }
    const uint32_t sound = g.ld32(desc() + 0x10);
    g.st32(obj + 0x34, sound);
    if (sound != 0)
        call(rdram, ctx, runtime, 0x10D908u, {g.ld32(0x3382F0u), 0, 1, 1});
    g.st32(obj + 0xC4, ~0u);
    uint32_t result = 0;

    for (uint32_t entry = g.ld32(list + 4); entry != 0; entry = g.ld32(entry))
    {
        if (g.ld32(entry + 8) != 8)
            continue;
        bool same = name == 0 || g.ld32(entry + 0xC) == 0;
        if (!same)
            same = call(rdram, ctx, runtime, g.ld32(0x7310B0u), {name, g.ld32(entry + 0xC)}) == 0;
        if (same)
            return ret(ctx, 0);
    }

    call(rdram, ctx, runtime, 0x17B168u, {obj, start}); // AddEntry_17B168
    addEntry(0xC, 0, 0, 2, 0, false);
    if (pair != 0)
        if (const uint32_t first = g.ld32(pair); first != 0)
        {
            const uint32_t second = g.ld32(pair + 4);
            addEntry(0xD, first, second, 4, 0, false);
        }
    findOrAdd(5, 0, 0);
    findOrAdd(6, 0, 0);
    if (flag() != 0)
        findOrAdd(0xB, 0, 0);
    if (name != 0)
    {
        uint32_t other = 0;
        if (flag() != 0)
            findOrAdd(0xB, 0x696E88u, 0);
        else if (const uint32_t owner = g.ld32(obj + 0xC); owner != 0)
        {
            other = call(rdram, ctx, runtime, 0x178960u, {owner}); // GetField8Then4
            if (call(rdram, ctx, runtime, 0x31287Cu, {name, other}) != 0) // strcmp
                findOrAdd(9, other, 0);
        }
        findOrAdd(1, name, other);
        findOrAdd(2, name, other);
        findOrAdd(3, name, argWord());
        result = findOrAdd(8, name, argWord());
    }
    if (pair != 0 && g.ld32(pair) != 0)
        addEntry(0xC, 0, 0, 0, 1, true);
    findOrAdd(0x10, 0, 0);
    findOrAdd(0xB, 0x696E98u, 0);
    addEntry(0x11, 0, 0, 0, 0, false);
    call(rdram, ctx, runtime, 0x17B168u, {obj, desc()}); // AddEntry_17B168
    findOrAdd(0xA, 0, 0);
    ret(ctx, result);
}
