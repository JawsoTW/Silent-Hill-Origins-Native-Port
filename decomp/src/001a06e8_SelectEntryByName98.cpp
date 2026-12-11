// 0x1A06E8 SelectEntryByName98(obj, name): h = IdHash(name, -1); the first 0x98-byte entry i (table = obj+0x804:
// {count, ?, entries}) whose hash (obj+0x808 array) is h and whose name (+4) StrEqualNoCase matches is made current:
// obj+0x80C = i, +0x810 = 0, memset(obj+0x850, 0, 0x20), +0x838 = entry+0x28, +0x834 = 1, +0x83C = entry+0x24,
// +0x894 = 1, +0x818 = 0; returns 1, or 0 if none.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A06E8, SelectEntryByName98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x804, kHashes = 0x808, kCurrent = 0x80C, kEntrySize = 0x98;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t name = reg64(ctx, 5);
    setReg64(ctx, 4, name);
    setReg(ctx, 5, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x197100u);
    const uint64_t h = reg64(ctx, 2);
    if (static_cast<int32_t>(g.ld32(g.ld32(obj + kTable))) <= 0)
        return ret(ctx, 0);
    for (int32_t i = 0;;)
    {
        if (sext(g.ld32(g.ld32(obj + kHashes) + (static_cast<uint32_t>(i) << 2))) == h)
        {
            setReg64(ctx, 4, name);
            setReg(ctx, 5, g.ld32(g.ld32(obj + kTable) + 8u) + static_cast<uint32_t>(i) * kEntrySize + 4u);
            call(rdram, ctx, runtime, 0x1971A0u);
            if (reg64(ctx, 2) != 0)
            {
                g.st32(obj + kCurrent, static_cast<uint32_t>(i));
                g.st32(obj + 0x810u, 0);
                setReg(ctx, 4, obj + 0x850u);
                setReg(ctx, 5, 0);
                setReg(ctx, 6, 0x20);
                call(rdram, ctx, runtime, 0x3124F4u);
                const uint32_t off = g.ld32(obj + kCurrent) * kEntrySize;
                const uint32_t table = g.ld32(obj + kTable);
                g.st32(obj + 0x838u, g.ld32(off + g.ld32(table + 8u) + 0x28u));
                const uint32_t v = g.ld32(off + g.ld32(table + 8u) + 0x24u);
                g.st32(obj + 0x834u, 1);
                g.st32(obj + 0x83Cu, v);
                g.st32(obj + 0x894u, 1);
                g.st32(obj + 0x818u, 0);
                return ret(ctx, 1);
            }
        }
        ++i;
        if (!(i < static_cast<int32_t>(g.ld32(g.ld32(obj + kTable)))))
            return ret(ctx, 0);
    }
}
