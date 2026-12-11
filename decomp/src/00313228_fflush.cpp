// 0x313228 fflush (fp) (newlib fflush.c): no fp flushes every open FILE (_fwalk(_impure_ptr, fflush)); else gives fp its reent
// (_impure_ptr) when it has none, runs __sinit (0x3133F8) once, and for a write stream (_flags bit 3) with a buffer
// writes out _p - _base through _write (+0x24, cookie +0x1C), resetting _p and _w (_bf._size, or 0 when line / not
// buffered); a write of 0 or less sets __SERR (0x40) and returns -1; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x313228, fflush, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (reg64(ctx, 4) == 0)
    {
        jal(rdram, ctx, runtime, 0x313A38u, {g.ld32(0x686CCCu), 0x313228u});
        retVoid(ctx);
        return;
    }
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    const uint16_t flags = g.ld16(fp + 0xC);
    uint32_t p = g.ld32(fp + 0x10);
    if ((flags & 8) == 0 || p == 0)
    {
        ret(ctx, 0);
        return;
    }
    int32_t n = static_cast<int32_t>(g.ld32(fp) - p);
    g.st32(fp, p);
    g.st32(fp + 8, (flags & 3) != 0 ? 0u : g.ld32(fp + 0x14));
    while (n > 0)
    {
        const uint32_t write = g.ld32(fp + 0x24);
        const uint32_t done = jal(rdram, ctx, runtime, write, {g.ld32(fp + 0x1C), p, static_cast<uint32_t>(n)});
        if (static_cast<int32_t>(done) <= 0)
        {
            g.st16(fp + 0xC, g.ld16(fp + 0xC) | 0x40);
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        n -= static_cast<int32_t>(done);
        p += done;
    }
    ret(ctx, 0);
}
