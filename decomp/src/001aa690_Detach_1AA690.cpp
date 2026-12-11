// 0x1AA690 Detach_1AA690(obj, item): the first slot holding item among the n at obj+0x1C (n at +0xE4) is removed (the
// later slots move down one, the last is cleared, n drops); then item's methods 0x1C and, for a non-zero item, 0xC
// with 3 run (vtable at +0x18).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA690, Detach_1AA690, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint64_t item64 = reg64(ctx, 5);
    const uint32_t base = obj + 0x1Cu;
    uint32_t at = base;
    setReg(ctx, 3, base);
    setReg(ctx, 2, base + (g.ld32(base + 0xC8u) << 2));
    if (at == base + (g.ld32(base + 0xC8u) << 2))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 5, base);
    for (;;)
    {
        if (sext(g.ld32(at)) == item64)
            break;
        at += 4u;
        const uint32_t end = base + (g.ld32(base + 0xC8u) << 2);
        setReg(ctx, 3, at);
        setReg(ctx, 2, end);
        if (at == end)
        {
            retVoid(ctx);
            return;
        }
    }
    const uint32_t end = base + (g.ld32(base + 0xC8u) << 2);
    uint32_t p = at + 4u;
    while (p != end)
    {
        g.st32(p - 4u, g.ld32(p));
        p += 4u;
    }
    g.st32(p - 4u, 0);
    g.st32(base + 0xC8u, g.ld32(base + 0xC8u) - 1u);
    setReg(ctx, 5, end);
    uint32_t vt = g.ld32(item + 0x18u);
    setReg(ctx, 3, vt);
    call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
         {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u))))});
    if (item64 == 0)
    {
        retVoid(ctx);
        return;
    }
    vt = g.ld32(item + 0x18u);
    setReg(ctx, 2, vt);
    call(rdram, ctx, runtime, g.ld32(vt + 0xCu),
         {item + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 8u)))), 3});
    retVoid(ctx);
}
