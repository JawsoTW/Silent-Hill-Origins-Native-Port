// 0x1DAD00 BuildLinkTable_1DAD00(obj): counts the members of the list at obj +0x18 (array +0x20, count +0x24) that
// pass 0x2EF700(member, 0) (A) and those for which 0x1E0468(member) is not negative (B). With neither it returns 0.
// Otherwise it allocates one block (0x44 header + 16 bytes per A and per B member) through the allocator at
// *0x7310D0, and with A members an extra A * 8-byte block (cleared by 0x3124F4; if that fails the main block is freed
// through *0x7310D4 and it returns 0). The header gets the counts (+0, +4), its arrays carved from the block: three
// A-sized ones (+0x8, +0xC, +0x10), three B-sized ones (+0x14, +0x18, +0x1C), +0x20, the extra block and its second
// half (+0x24, +0x28), +0x2C, with +0x30 .. +0x40 cleared (an empty side has its pointers set to 0), then every
// array entry cleared, the table filled by 0x1DB0B0(obj, table), and returns the table.
// The function list runs this entry on into the next functions; only this first function is written here.
// a2 / a3 / t0 / t1 as the last clearing loop leaves them
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DAD00, BuildLinkTable_1DAD00, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0xA0);
    {
        uint64_t q[18];
        std::memcpy(q, &ctx->r[16], 128);
        std::memcpy(q + 16, &ctx->r[30], 16);
        const uint32_t slots[8] = {0x90u, 0x80u, 0x70u, 0x60u, 0x50u, 0x40u, 0x30u, 0x20u}; // s0 .. s7
        for (uint32_t k = 0; k < 8; ++k)
        {
            g.st64(f.at(slots[k]), q[2 * k]);
            g.st64(f.at(slots[k] + 8u), q[2 * k + 1]);
        }
        g.st64(f.at(0x10u), q[16]);
        g.st64(f.at(0x18u), q[17]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    int32_t countA = 0, countB = 0;
    if (const uint32_t list = g.ld32(obj + 0x18u); list != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list + 0x24u));
        for (int32_t i = 0; i < n; ++i)
            if (const uint32_t member = g.ld32(g.ld32(list + 0x20u) + i * 4u); member != 0)
                if (call(rdram, ctx, runtime, 0x2EF700u, {member, 0}) != 0)
                    ++countA;
    }
    if (const uint32_t list = g.ld32(obj + 0x18u); list != 0)
    {
        const int32_t n = static_cast<int32_t>(g.ld32(list + 0x24u));
        for (int32_t i = 0; i < n; ++i)
            if (const uint32_t member = g.ld32(g.ld32(list + 0x20u) + i * 4u); member != 0)
                if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x1E0468u, {member})) >= 0)
                    ++countB;
    }
    if (countA == 0 && countB == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a4 = static_cast<uint32_t>(countA) * 4u, b4 = static_cast<uint32_t>(countB) * 4u;
    const uint32_t size = static_cast<uint32_t>(countA) * 12u + static_cast<uint32_t>(countB) * 12u + 0x44u + a4 + b4;
    const uint32_t table = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {size, 0, a4, b4});
    if (table == 0)
    {
        ret(ctx, 0);
        return;
    }
    uint32_t extra = 0;
    if (countA > 0)
    {
        extra = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {static_cast<uint32_t>(countA) * 8u, 0});
        if (extra != 0)
            call(rdram, ctx, runtime, 0x3124F4u, {extra, 0, static_cast<uint32_t>(countA) * 8u});
    }
    if (extra == 0 && countA != 0)
    {
        setReg(ctx, 6, static_cast<uint32_t>(countA) * 8u); // a2 keeps the extra block's size
        call(rdram, ctx, runtime, g.ld32(0x7310D4u), {table});
        ret(ctx, 0);
        return;
    }
    const uint32_t sidesA = table + 0xCu, sidesB = table + 0x18u;
    g.st32(table + 0x0u, static_cast<uint32_t>(countA));
    g.st32(table + 0x4u, static_cast<uint32_t>(countB));
    for (const uint32_t off : {0x30u, 0x34u, 0x3Cu, 0x40u, 0x38u})
        g.st32(table + off, 0);
    g.st32(table + 0x8u, table + 0x44u);
    uint32_t at = table + 0x44u + a4;
    for (uint32_t k = 0; k < 2; ++k, at += a4)
        g.st32(sidesA + k * 4u, at);
    g.st32(table + 0x14u, at);
    at += b4;
    for (uint32_t k = 0; k < 2; ++k, at += b4)
        g.st32(sidesB + k * 4u, at);
    g.st32(table + 0x2Cu, at + a4);
    g.st32(table + 0x28u, extra + a4);
    g.st32(table + 0x20u, at);
    g.st32(table + 0x24u, extra);
    if (countA == 0)
    {
        g.st32(table + 0x20u, 0);
        g.st32(table + 0x8u, 0);
        g.st32(table + 0x10u, 0);
        g.st32(table + 0xCu, 0);
    }
    if (countB == 0)
    {
        g.st32(table + 0x2Cu, 0);
        g.st32(table + 0x14u, 0);
        g.st32(table + 0x1Cu, 0);
        g.st32(table + 0x18u, 0);
    }
    setReg(ctx, 9, sidesB);
    for (int32_t i = 0; i < countA; ++i)
    {
        g.st32(g.ld32(table + 0x8u) + i * 4u, 0);
        for (uint32_t k = 0; k < 2; ++k)
            g.st32(g.ld32(sidesA + k * 4u) + i * 4u, 0);
        g.st32(g.ld32(table + 0x20u) + i * 4u, 0);
        setReg(ctx, 6, i * 4u);
        setReg(ctx, 7, i + 1u);
        setReg(ctx, 8, sidesA);
    }
    for (int32_t i = 0; i < countB; ++i)
    {
        g.st32(g.ld32(table + 0x14u) + i * 4u, 0);
        for (uint32_t k = 0; k < 2; ++k)
            g.st32(g.ld32(sidesB + k * 4u) + i * 4u, 0);
        g.st32(g.ld32(table + 0x2Cu) + i * 4u, 0);
        setReg(ctx, 6, i * 4u);
        setReg(ctx, 7, i + 1u);
        setReg(ctx, 8, sidesB);
    }
    call(rdram, ctx, runtime, 0x1DB0B0u, {obj, table});
    ret(ctx, table);
}
