// 0x1AA160 Remove_1AA160(obj, item): the first slot holding item among the n at obj (n at +0xC8): 0x1A97D8(obj+0xD0,
// item) and item's method 0x1C (vtable at +0x50) run, the later slots move down one, the last is cleared and n drops.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA160, Remove_1AA160, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    const uint32_t n = g.ld32(obj + 0xC8u);
    setReg(ctx, 2, n);
    if (n == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t at = obj;
    setReg(ctx, 2, obj + (n << 2));
    if (at == obj + (n << 2))
    {
        retVoid(ctx);
        return;
    }
    for (;;)
    {
        if (sext(g.ld32(at)) == item64)
        {
            call(rdram, ctx, runtime, 0x1A97D8u, {obj + 0xD0u, item});
            const uint32_t vt = g.ld32(item + 0x50u);
            const uint32_t fn = g.ld32(vt + 0x1Cu);
            setReg(ctx, 2, vt);
            setReg(ctx, 3, fn);
            call(rdram, ctx, runtime, fn,
                 {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))))});
            const uint32_t end = obj + (g.ld32(obj + 0xC8u) << 2);
            uint32_t p = at + 4u;
            while (p != end)
            {
                g.st32(p - 4u, g.ld32(p));
                p += 4u;
            }
            g.st32(p - 4u, 0);
            setReg(ctx, 3, p);
            setReg(ctx, 4, end);
            setReg(ctx, 2, g.ld32(obj + 0xC8u) - 1u);
            g.st32(obj + 0xC8u, g.ld32(obj + 0xC8u) - 1u);
            retVoid(ctx);
            return;
        }
        at += 4u;
        const uint32_t end = obj + (g.ld32(obj + 0xC8u) << 2);
        setReg(ctx, 2, end);
        if (at == end)
            break;
    }
    retVoid(ctx);
}
