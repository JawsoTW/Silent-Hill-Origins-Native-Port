// 0x1ED3E0 TreeClear_1E7EC8(node): node+0x12C = 0; if node+0 is set and table[i], table[j] are both set (table =
// (node+4)+8, i = node+8, j = node+0xC): 0x1E7EC8(table[i], table[j], node+0, 0); then the same for the children at
// +0x14 and +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED3E0, TreeClear_1E7EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0);
    g.st32(n + 0x12Cu, 0);
    const uint32_t p = g.ld32(n);
    setReg(ctx, 6, p);
    if (p != 0)
    {
        const uint32_t a0 = g.ld32(n + 4u);
        uint32_t i = g.ld32(n + 8u);
        const uint32_t tab = g.ld32(a0 + 8u);
        uint32_t j = g.ld32(n + 0xCu);
        i = (i << 2) + tab;
        const uint32_t x = g.ld32(i);
        j = (j << 2) + tab;
        const uint32_t y = g.ld32(j);
        setReg(ctx, 2, i);
        setReg(ctx, 4, x);
        setReg(ctx, 5, y);
        if (x != 0 && y != 0)
        {
            setReg(ctx, 7, 0);
            call(rdram, ctx, runtime, 0x1E7EC8u);
        }
    }
    uint32_t c = g.ld32(n + 0x14u);
    setReg(ctx, 4, c);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1ED3E0u);
    c = g.ld32(n + 0x10u);
    setReg(ctx, 4, c);
    if (c != 0)
        call(rdram, ctx, runtime, 0x1ED3E0u);
    retVoid(ctx);
}
