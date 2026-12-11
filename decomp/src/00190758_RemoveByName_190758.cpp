// 0x190758 RemoveByName_190758(table, name): hashes the name (IdHash (0x197100)(name, -1), done twice by the game; 0
// for no name) and walks the list table->+0x20 {entry, next}: the first entry whose hash +0x4C matches and whose name
// +0x28 is the same ignoring case (StrEqualNoCase (0x1971A0)(name, entry + 0x28)) is put in a word on the stack and
// removed with RemoveEntry_190998 (0x190998)(table, &word). Returns 1 if one was removed, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x190758, RemoveByName_190758, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t tableWhole = reg64(ctx, 4), name = reg64(ctx, 5);
    const uint32_t table = static_cast<uint32_t>(tableWhole);
    const Frame frame(ctx, 0x70);
    uint64_t hash = 0;
    if (name != 0)
    {
        setReg64(ctx, 4, name);
        setReg(ctx, 5, -1);
        call(rdram, ctx, runtime, 0x197100u);
        setReg64(ctx, 4, name);
        setReg(ctx, 5, -1);
        call(rdram, ctx, runtime, 0x197100u);
        hash = reg64(ctx, 2);
    }
    uint32_t found = 0;
    for (uint32_t link = g.ld32(table + 0x20); link != 0; link = g.ld32(link + 4))
    {
        const uint32_t entry = g.ld32(link);
        if (hash != sext(g.ld32(entry + 0x4C)))
            continue;
        setReg64(ctx, 4, name);
        setReg(ctx, 5, entry + 0x28);
        call(rdram, ctx, runtime, 0x1971A0u);
        if (reg64(ctx, 2) != 0)
        {
            found = g.ld32(link);
            break;
        }
    }
    const uint32_t word = frame.at(0);
    g.st32(word, found);
    if (found == 0)
        return ret(ctx, 0u);
    setReg64(ctx, 4, tableWhole);
    setReg(ctx, 5, word);
    call(rdram, ctx, runtime, 0x190998u);
    ret(ctx, 1u);
}
