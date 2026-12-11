// 0x31FCF8 swsetup (fp): newlib's __swsetup (ready a stream for writing): the reent / __sinit check (as 0x313338); not open for
// writing (flag 8): -1 unless it may be (flag 0x10), then a read buffer is dropped (flag 4: flags &= ~0x24, p =
// buffer, r = 0) and flag 8 set. No buffer yet: __smakebuf (0x313B58). Line buffered (flag 1): w = 0 and lbfsize =
// -bufsize; else w = 0 when unbuffered (flag 2), else bufsize. Returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x31FCF8, swsetup, ps2x_decomp::Calls)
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
    const uint32_t flags = g.ld16(fp + 0xC);
    if ((flags & 8u) == 0)
    {
        if ((flags & 0x10u) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        if ((flags & 4u) != 0)
        {
            const uint32_t buf = g.ld32(fp + 0x10);
            g.st16(fp + 0xC, static_cast<uint16_t>(flags & 0xFFDBu));
            g.st32(fp, buf);
            g.st32(fp + 4, 0);
        }
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 8u));
    }
    if (g.ld32(fp + 0x10) == 0)
        jal(rdram, ctx, runtime, 0x313B58u, {fp});
    const uint32_t fl = g.ld16(fp + 0xC);
    if ((fl & 1u) != 0)
    {
        const uint32_t size = g.ld32(fp + 0x14);
        g.st32(fp + 8, 0);
        g.st32(fp + 0x18, 0u - size);
    }
    else
        g.st32(fp + 8, (fl & 2u) != 0 ? 0u : g.ld32(fp + 0x14));
    ret(ctx, 0);
}
