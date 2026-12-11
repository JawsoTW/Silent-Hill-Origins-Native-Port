// 0x2EEBC8 CreateHandle (src, h): h->+4 = 0x24A160(4, src->+4 | 0x30000) (0 gives 0); h->+0 = src, and p = 0x24A270(src->+0x10, src->+4 |
// 0x30000) gets *p = h; when p is 0 (or src is), frees h->+4 with 0x24A4C8 and returns 0; else returns h
#include "decomp_d.h"

PS2X_DECOMP(0x2EEBC8, CreateHandle, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t src64 = reg64(ctx, 4), h64 = reg64(ctx, 5);
    const uint32_t src = static_cast<uint32_t>(src64), h = static_cast<uint32_t>(h64);
    const uint32_t mem = jal(rdram, ctx, runtime, 0x24A160u, {4u, g.ld32(src + 4) | 0x30000u});
    g.st32(h + 4, mem);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t kind = g.ld32(src + 4) | 0x30000u;
    g.st32(h, src);
    const uint32_t p = jal(rdram, ctx, runtime, 0x24A270u, {g.ld32(src + 0x10), kind});
    uint64_t ok = 0;
    if (reg64(ctx, 2) != 0)
    {
        g.st32(p, h);
        ok = src64;
    }
    if (ok == 0)
    {
        jal(rdram, ctx, runtime, 0x24A4C8u, {g.ld32(h + 4)});
        ret(ctx, 0);
        return;
    }
    setReg64(ctx, 2, h64);
    retVoid(ctx);
}
