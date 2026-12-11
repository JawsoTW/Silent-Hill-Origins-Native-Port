// 0x135150 GetPartEntries135150(obj, recA, recB, out1, out2 in t0, out3 in t1, out4 in t2): looks up (and
// caches in obj->+0x19CC ..) the indices of the named parts 5 and 3 (CallFindIndex16_101A20 (0x101A20)) and their
// entries (Entry64AtEC (0x101A60)); then, from the table at obj->+0xF0 when obj->+0x2A4 is set
// (CallFindIndex16_101A40
// (0x101A40) and Entry64AtF0 (0x101AA8)) or else from the one at obj->+0xEC, the entries of parts 4, 5 (3 tables
// in the second case uses the cached part 5), 0x1E and 0x1F go to *out1 .. *out4 and the records of the first two
// (table->+0x20 + index * its +0x24 + 0x4C, cached) to *recA / *recB when given; returns the last one stored
#include "ps2x_decomp.h"

PS2X_DECOMP(0x135150, GetPartEntries135150, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t objWhole = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0), recA = arg(ctx, 1), recB = arg(ctx, 2), out1 = arg(ctx, 3);
    const uint32_t out2 = reg(ctx, 8), out3 = reg(ctx, 9), out4 = reg(ctx, 10);
    const uint32_t none = 0xFFFFFFFFu;
    auto lookup = [&](uint32_t fn, uint64_t a1) {
        setReg64(ctx, 4, objWhole);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    auto word = [&](uint32_t off) { return static_cast<uint64_t>(sext(g.ld32(obj + off))); };
    auto record = [&](uint32_t table, uint32_t index) {
        const uint32_t base = g.ld32(g.ld32(obj + table) + 0x20);
        return base + index * g.ld32(base + 0x24) + 0x4C;
    };
    if (g.ld32(obj + 0x19D4) == none)
        g.st32(obj + 0x19D4, static_cast<uint32_t>(lookup(0x101A20u, 5)));
    if (g.ld32(obj + 0x19CC) == 0)
        g.st32(obj + 0x19CC, static_cast<uint32_t>(lookup(0x101A60u, word(0x19D4))));
    if (g.ld32(obj + 0x19D8) == none)
        g.st32(obj + 0x19D8, static_cast<uint32_t>(lookup(0x101A20u, 3)));
    if (g.ld32(obj + 0x19D0) == 0)
        g.st32(obj + 0x19D0, static_cast<uint32_t>(lookup(0x101A60u, word(0x19D8))));
    uint32_t idxA, idxB, cacheA, cacheB, find, entry, table;
    if (g.ld32(obj + 0x2A4) != 0)
    {
        idxA = 0x19EC; cacheA = 0x19F0; idxB = 0x19E8; cacheB = 0x19F4;
        find = 0x101A40u; entry = 0x101AA8u; table = 0xF0;
    }
    else
    {
        idxA = 0x19DC; cacheA = 0x19E0; idxB = 0x19D4; cacheB = 0x19E4;
        find = 0x101A20u; entry = 0x101A60u; table = 0xEC;
    }
    if (g.ld32(obj + idxA) == none)
        g.st32(obj + idxA, static_cast<uint32_t>(lookup(find, 4)));
    if (g.ld32(obj + cacheA) == 0)
        g.st32(obj + cacheA, record(table, g.ld32(obj + idxA)));
    g.st32(out1, static_cast<uint32_t>(lookup(entry, word(idxA))));
    if (table == 0xF0 && g.ld32(obj + idxB) == none)
        g.st32(obj + idxB, static_cast<uint32_t>(lookup(find, 5)));
    if (g.ld32(obj + cacheB) == 0)
        g.st32(obj + cacheB, record(table, g.ld32(obj + idxB)));
    const uint32_t e2 = static_cast<uint32_t>(lookup(entry, word(idxB)));
    g.st32(out2, e2);
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x1E);
    call(rdram, ctx, runtime, find);
    g.st32(out3, static_cast<uint32_t>(lookup(entry, reg64(ctx, 2))));
    setReg64(ctx, 4, objWhole);
    setReg(ctx, 5, 0x1F);
    call(rdram, ctx, runtime, find);
    g.st32(out4, static_cast<uint32_t>(lookup(entry, reg64(ctx, 2))));
    if (recA != 0)
    {
        ret(ctx, g.ld32(obj + cacheA));
        g.st32(recA, g.ld32(obj + cacheA));
    }
    if (recB != 0)
    {
        ret(ctx, g.ld32(obj + cacheB));
        g.st32(recB, g.ld32(obj + cacheB));
    }
    retVoid(ctx);
}
