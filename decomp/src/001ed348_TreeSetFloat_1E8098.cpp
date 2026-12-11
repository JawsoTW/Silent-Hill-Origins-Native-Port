// 0x1ED348 TreeSetFloat_1E8098(node, f12): if node+0 is set: (node+0)+4 = node+0x12C = f12 and 0x1E8098(table[i],
// table[j], node+0) with table = (node+4)+8, i = node+8, j = node+0xC; then the same for the children at +0x14
// and +0x10.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1ED348, TreeSetFloat_1E8098, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t n = arg(ctx, 0);
    const float v = ctx->f[12];
    const uint32_t p = g.ld32(n);
    setReg(ctx, 6, p);
    if (p != 0)
    {
        const uint32_t a1 = g.ld32(n + 4u);
        uint32_t i = g.ld32(n + 8u);
        uint32_t j = g.ld32(n + 0xCu);
        const uint32_t tab = g.ld32(a1 + 8u);
        j = (j << 2) + tab;
        i = (i << 2) + tab;
        setReg(ctx, 2, i);
        setReg(ctx, 4, g.ld32(i));
        setReg(ctx, 5, g.ld32(j));
        g.stf(p + 4u, v);
        g.stf(n + 0x12Cu, v);
        setReg(ctx, 6, g.ld32(n));
        call(rdram, ctx, runtime, 0x1E8098u);
    }
    uint32_t c = g.ld32(n + 0x14u);
    setReg(ctx, 4, c);
    if (c != 0)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x1ED348u);
    }
    c = g.ld32(n + 0x10u);
    setReg(ctx, 4, c);
    if (c != 0)
    {
        ctx->f[12] = v;
        call(rdram, ctx, runtime, 0x1ED348u);
    }
    retVoid(ctx);
}
