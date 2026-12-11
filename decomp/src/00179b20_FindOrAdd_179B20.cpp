// 0x179B20 FindOrAdd_179B20(owner, key, name, name2, a, b): returns the entry of owner's list (head +0x18, tail
// +0x1C, count +0x14; entry {next, prev, key, name, name2, a, b}) whose key matches and whose name matches too
// (no name asked, no name kept, or the compare function at 0x7310B0 says 0). Otherwise allocates a new 0x1C-byte
// entry (0x2023C0 (0x1C, 2)), fills it (copies of the names by DuplicateString (0x206D58)), appends it, counts it and
// calls SetGlobal338B30_192468 (0x192468)(0). v0 = the entry.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x179B20, FindOrAdd_179B20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), a = arg(ctx, 4), b = arg(ctx, 5);
    const uint64_t key = reg64(ctx, 5), name = reg64(ctx, 6), name2 = reg64(ctx, 7);
    const Frame frame(ctx, 0x90);
    constexpr uint32_t kCompare = 0x73108Cu + 0x24;
    auto sx = [](uint32_t v) { return static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(v))); };
    for (uint32_t entry = g.ld32(owner + 0x18); entry != 0; entry = g.ld32(entry))
    {
        if (sx(g.ld32(entry + 8)) != key)
            continue;
        bool same = true;
        if (name != 0)
        {
            const uint32_t kept = g.ld32(entry + 0xC);
            if (kept != 0)
            {
                setReg64(ctx, 4, name);
                setReg(ctx, 5, kept);
                same = call(rdram, ctx, runtime, g.ld32(kCompare)) == 0;
            }
        }
        if (same)
            return ret(ctx, entry);
    }
    const uint32_t entry = call(rdram, ctx, runtime, 0x2023C0u, {0x1C, 2});
    g.st32(entry + 8, static_cast<uint32_t>(key));
    g.st32(entry, 0);
    g.st32(entry + 4, 0);
    setReg64(ctx, 4, name);
    setReg(ctx, 5, 0);
    g.st32(entry + 0xC, call(rdram, ctx, runtime, 0x206D58u));
    setReg64(ctx, 4, name2);
    setReg(ctx, 5, 0);
    g.st32(entry + 0x10, call(rdram, ctx, runtime, 0x206D58u));
    g.st32(entry + 0x14, a);
    g.st32(entry + 0x18, b);
    const uint32_t tail = g.ld32(owner + 0x1C);
    g.st32(entry, 0);
    g.st32(entry + 4, tail);
    if (g.ld32(owner + 0x1C) != 0)
        g.st32(g.ld32(owner + 0x1C), entry);
    if (g.ld32(owner + 0x18) == 0)
        g.st32(owner + 0x18, entry);
    g.st32(owner + 0x1C, entry);
    g.st32(owner + 0x14, g.ld32(owner + 0x14) + 1);
    call(rdram, ctx, runtime, 0x192468u, {0});
    ret(ctx, entry);
}
