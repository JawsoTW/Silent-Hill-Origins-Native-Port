// 0x313510 fread (buf, size, count, fp) (newlib fread.c): copies size * count bytes from fp's buffer (_p +0, _r +4; a negative _r
// counts as 0) with memcpy (0x3134E0), refilling with __srefill (0x313CB8) whenever it runs dry; when a refill fails
// returns the whole items read so far ((total - left) / size); else count
#include "decomp_d.h"

PS2X_DECOMP(0x313510, fread, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 3);
    const uint64_t size = reg64(ctx, 5), count = reg64(ctx, 6);
    uint32_t buf = arg(ctx, 0);
    const uint32_t total = arg(ctx, 2) * arg(ctx, 1);
    if (total == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (static_cast<int32_t>(g.ld32(fp + 4)) < 0)
        g.st32(fp + 4, 0);
    uint32_t left = total;
    for (uint32_t avail = g.ld32(fp + 4); sext(avail) < sext(left); avail = g.ld32(fp + 4))
    {
        left -= avail;
        jal(rdram, ctx, runtime, 0x3134E0u, {buf, g.ld32(fp), avail});
        buf += avail;
        g.st32(fp, g.ld32(fp) + avail);
        jal(rdram, ctx, runtime, 0x313CB8u, {fp});
        if (reg64(ctx, 2) != 0)
        {
            if (size == 0)
                divZeroBreak(rdram, ctx, runtime);
            ret(ctx, divuLo(ctx, total - left, static_cast<uint32_t>(size)));
            return;
        }
    }
    jal(rdram, ctx, runtime, 0x3134E0u, {buf, g.ld32(fp), left});
    const uint32_t r = g.ld32(fp + 4), p = g.ld32(fp);
    g.st32(fp + 4, r - left);
    g.st32(fp, p + left);
    setReg64(ctx, 2, count);
    retVoid(ctx);
}
