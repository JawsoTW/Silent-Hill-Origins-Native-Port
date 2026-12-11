// 0x1F31D0 LoadAreaTable_1F31D0(): unless the table *0x33EABC is already the one for area *0x33EAC4 (its +0xC),
// builds a new one (0x2023C0(0x10, 2)): sets the name "\0A\0B" through 0x317700, reads the file named by
// 0x313F10(buf, 0x6A2568, (0x1F35A0())+4) whole (0x2053E8(buf, 0, 0)) and keeps {data, entries = data+8, strings
// after the +4 entries, area}; each 8-byte entry's +4 offset becomes a pointer into the strings (2 bytes a unit).
// Then 0x216F18((0x1F35A0())+0xC), the table goes to *0x33EABC and 0x1873C8() runs.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F31D0, LoadAreaTable_1F31D0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x460);
    {
        uint64_t q[8];
        std::memcpy(q, &ctx->r[16], 64);
        g.st64(f.at(0x450u), q[0]); // the prologue's saves
        g.st64(f.at(0x458u), q[1]);
        g.st64(f.at(0x440u), q[2]);
        g.st64(f.at(0x448u), q[3]);
        g.st64(f.at(0x430u), q[4]);
        g.st64(f.at(0x438u), q[5]);
        g.st64(f.at(0x420u), q[6]);
        g.st64(f.at(0x428u), q[7]);
        g.st64(f.at(0x410u), reg64(ctx, 31));
    }
    const uint32_t kTable = 0x33EABCu, kArea = 0x33EAC4u;
    const uint32_t old = g.ld32(kTable);
    setReg(ctx, 3, old);
    if (old != 0)
    {
        setReg(ctx, 3, g.ld32(old + 0xCu));
        setReg(ctx, 2, g.ld32(kArea));
        if (g.ld32(kArea) == g.ld32(old + 0xCu))
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t table = call(rdram, ctx, runtime, 0x2023C0u, {0x10u, 2});
    const uint32_t name = f.at(0), path = f.at(0x10u);
    const uint32_t area = g.ld32(kArea);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 8});
    g.st8(name + 1u, 0x41u);
    g.st8(name + 3u, 0x42u);
    call(rdram, ctx, runtime, 0x317700u, {name});
    const uint32_t info = call(rdram, ctx, runtime, 0x1F35A0u, {});
    call(rdram, ctx, runtime, 0x313F10u, {path, 0x6A2568u, g.ld32(info + 4u)});
    const uint32_t data = call(rdram, ctx, runtime, 0x2053E8u, {path, 0, 0});
    g.st32(table, data);
    g.st32(table + 4u, data + 8u);
    g.st32(table + 0xCu, area);
    const uint32_t strings = data + 8u + (g.ld32(data + 4u) << 3);
    g.st32(table + 8u, strings);
    setReg(ctx, 4, strings);
    int32_t i = 0;
    if (static_cast<int32_t>(g.ld32(data + 4u)) > 0)
    {
        uint32_t p = 0;
        do
        {
            const uint32_t e = (static_cast<uint32_t>(i) << 3) + g.ld32(table + 4u);
            p = g.ld32(table + 8u) + (g.ld32(e + 4u) << 1);
            ++i;
            g.st32(e + 4u, p);
        } while (i < static_cast<int32_t>(g.ld32(g.ld32(table) + 4u)));
        setReg(ctx, 5, p);
    }
    setReg(ctx, 6, static_cast<uint32_t>(i));
    call(rdram, ctx, runtime, 0x216F18u, {g.ld32(info + 0xCu)});
    g.st32(kTable, table);
    call(rdram, ctx, runtime, 0x1873C8u, {});
    retVoid(ctx);
}
