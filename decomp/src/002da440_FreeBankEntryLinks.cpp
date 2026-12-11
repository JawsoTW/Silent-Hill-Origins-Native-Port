// 0x2DA440 FreeBankEntryLinks(bank, index, kind): unlinks and frees every link node in one of a bank's lists. The
// list table is the bank's +0x20 block (plus *(+0)+0x40 & 0x0FFFFFFF, and 4 more with flag 2 of +0x1C), or without
// a block +0x28 (+0x2C with flag 2). Kind 1 lists are 0xC bytes each (head +0, end +4) with nodes linked 0x14 into
// themselves, the others 8 bytes (from the table's +4) with nodes linked at 0xC. Each node is taken off its two
// rings (+0xC/+0x10 and +0x14/+0x18) and freed to the pool 0x707C48 (FreePoolBlock 0x2E07A8). Returns the bank.
// 0x50-byte frame: ra +0, s3 +0x10, s2 +0x20, s1 +0x30, s0 +0x40.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2DA440, FreeBankEntryLinks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t bank64 = reg64(ctx, 4);
    const uint32_t bank = reg(ctx, 4), index = reg(ctx, 5), kind = reg(ctx, 6);
    Frame f(ctx, 0x50);
    const uint32_t sp = f.at(0);
    uint64_t s[8]; // s0-s3
    std::memcpy(s, &ctx->r[16], sizeof s);
    g.st64(sp + 0x20u, s[4]);
    g.st64(sp + 0x28u, s[5]);
    g.st64(sp + 0x40u, s[0]);
    g.st64(sp + 0x48u, s[1]);
    g.st64(sp + 0x30u, s[2]);
    g.st64(sp + 0x38u, s[3]);
    g.st64(sp + 0x10u, s[6]);
    g.st64(sp + 0x18u, s[7]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    const uint32_t block = g.ld32(bank + 0x20u), flags = g.ld32(bank + 0x1Cu);
    uint32_t table;
    if (block != 0)
        table = block + (g.ld32(g.ld32(bank) + 0x40u) & 0x0FFFFFFFu) + ((flags & 2u) ? 4u : 0u);
    else
        table = (flags & 2u) ? bank + 0x2Cu : bank + 0x28u;
    const auto freeAll = [&](uint32_t list, uint32_t link) {
        uint32_t at = g.ld32(list);
        const uint32_t end = g.ld32(list + 4u);
        while (at != end)
        {
            const uint32_t node = at - link;
            at = g.ld32(at);
            g.st32(g.ld32(node + 0x10u), g.ld32(node + 0xCu)); // off the first ring
            g.st32(g.ld32(node + 0xCu) + 4u, g.ld32(node + 0x10u));
            const uint32_t prev = g.ld32(node + 0x18u);
            g.st32(prev, g.ld32(node + 0x14u)); // and the second
            setReg(ctx, 4, 0x707C48u);
            setReg(ctx, 5, node);
            setReg(ctx, 6, prev);
            setReg(ctx, 7, node);
            g.st32(g.ld32(node + 0x14u) + 4u, g.ld32(node + 0x18u));
            call(rdram, ctx, runtime, 0x2E07A8u);
        }
    };
    if (kind == 1u)
        freeAll(g.ld32(table) + index * 0xCu, 0x14u);
    else
        freeAll(g.ld32(table + 4u) + index * 8u, 0xCu);
    std::memcpy(&ctx->r[16], s, sizeof s);
    setReg64(ctx, 31, ra);
    setReg64(ctx, 2, bank64);
    retVoid(ctx);
}
