// 0x313CB8 __srefill (fp) (newlib refill.c): gives fp its reent and runs __sinit when needed; _r = 0; at end of file (__SEOF) or not
// readable gives -1; a read/write stream that was writing is flushed (fflush) and switched to reading; pushed-back data
// (_ub) is used first when there is some; else makes a buffer when there is none (__smakebuf 0x313B58), flushes line /
// unbuffered output streams (_fwalk with 0x313C98) and reads one buffer (_read +0x20, cookie +0x1C, _bf +0x10 / +0x14);
// a read of 0 sets __SEOF, an error __SERR, both returning -1; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x313CB8, __srefill, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    const uint16_t flags = g.ld16(fp + 0xC);
    g.st32(fp + 4, 0);
    if (flags & 0x20)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if ((flags & 4) == 0)
    {
        if ((flags & 0x10) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if (flags & 8)
        {
            jal(rdram, ctx, runtime, 0x313228u, {fp});
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 0xFFFFFFFFu);
                return;
            }
            const uint16_t now = g.ld16(fp + 0xC);
            g.st32(fp + 8, 0);
            g.st32(fp + 0x18, 0);
            g.st16(fp + 0xC, now & 0xFFF7);
        }
        g.st16(fp + 0xC, g.ld16(fp + 0xC) | 4);
    }
    else if (g.ld32(fp + 0x30) != 0)
    {
        const uint32_t ur = g.ld32(fp + 0x3C);
        g.st32(fp + 4, ur);
        if (ur != 0)
        {
            g.st32(fp, g.ld32(fp + 0x38));
            ret(ctx, 0);
            return;
        }
    }
    if (g.ld32(fp + 0x10) == 0)
        jal(rdram, ctx, runtime, 0x313B58u, {fp});
    if (g.ld16(fp + 0xC) & 3)
        jal(rdram, ctx, runtime, 0x313A38u, {g.ld32(fp + 0x54), 0x313C98u});
    const uint32_t base = g.ld32(fp + 0x10), read = g.ld32(fp + 0x20), cookie = g.ld32(fp + 0x1C), size = g.ld32(fp + 0x14);
    g.st32(fp, base);
    jal(rdram, ctx, runtime, read, {cookie, base, size});
    const uint64_t got = reg64(ctx, 2);
    uint16_t now = g.ld16(fp + 0xC);
    g.st32(fp + 4, static_cast<uint32_t>(got));
    now &= 0xDFFF;
    g.st16(fp + 0xC, now);
    if (static_cast<int32_t>(got) > 0)
    {
        ret(ctx, 0);
        return;
    }
    now |= got != 0 ? 0x40 : 0x20;
    g.st32(fp + 4, 0);
    g.st16(fp + 0xC, now);
    ret(ctx, 0xFFFFFFFFu);
}
