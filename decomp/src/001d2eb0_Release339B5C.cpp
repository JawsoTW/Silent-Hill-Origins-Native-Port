// 0x1D2EB0 Release339B5C(): with p = the object at 0x339B5C: if p is set, its virtual function in slot 0x70 of its
// table (word at p+8): {s16 this-adjust, function at +0x74}, as fn(p + adjust, p). Then if the word at 0x339B60 is set:
// if p (read again) is set, slot 0x08 (function at +0x0C) as fn(p + adjust, 3, p) (deletes it) and 0x339B5C = 0; then
// 0x339B60 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2EB0, Release339B5C, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = g.ld32(0x339B5Cu);
    setReg(ctx, 5, p);
    if (p != 0)
    {
        const uint32_t table = g.ld32(p + 8u);
        setReg(ctx, 2, table);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x70u));
        const uint32_t fn = g.ld32(table + 0x74u);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, p + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        call(rdram, ctx, runtime, fn);
    }
    const uint32_t owned = g.ld32(0x339B60u);
    setReg(ctx, 2, owned);
    const uint32_t q = g.ld32(0x339B5Cu);
    setReg(ctx, 6, q);
    if (owned != 0)
    {
        setReg(ctx, 5, 3);
        if (q != 0)
        {
            const uint32_t table = g.ld32(q + 8u);
            setReg(ctx, 2, table);
            const int16_t adjust = static_cast<int16_t>(g.ld16(table + 8u));
            const uint32_t fn = g.ld32(table + 0xCu);
            setReg(ctx, 3, fn);
            setReg(ctx, 4, q + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
            call(rdram, ctx, runtime, fn);
            g.st32(0x339B5Cu, 0);
        }
        g.st32(0x339B60u, 0);
    }
    retVoid(ctx);
}
