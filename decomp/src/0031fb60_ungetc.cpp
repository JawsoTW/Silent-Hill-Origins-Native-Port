// 0x31FB60 ungetc (c, fp) (newlib): -1 for EOF; with fp's reent (+0x54, the default 0x686CCC when unset) initialised (__sinit 0x3133F8 when
// its +0x38 is 0), clears __SEOF; a stream not open for reading needs __SRW (else -1) and is flushed first when writing
// (fflush 0x313228; -1 when that fails; then _r = _lbfsize = 0, __SWR cleared), then __SRD set; the byte goes back into
// the ungetc buffer (+0x30, size +0x34: past it a message 0x6B2350 is written (0x3218E8(1, .., 0x44)) and -1), or back
// over the last byte read when it is the same, or into a new 3-byte ungetc buffer (+0x40..) saving _p and _r; returns
// c & 0xFF
#include "decomp_d.h"

PS2X_DECOMP(0x31FB60, ungetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint32_t fp = arg(ctx, 1), c = arg(ctx, 0) & 0xFF;
    if (reg64(ctx, 4) == ~0ull)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(fp + 0x54) == 0)
        g.st32(fp + 0x54, g.ld32(0x686CCCu));
    const uint32_t reent = g.ld32(fp + 0x54);
    if (g.ld32(reent + 0x38) == 0)
        jal(rdram, ctx, runtime, 0x3133F8u, {reent});
    uint16_t flags = static_cast<uint16_t>(g.ld16(fp + 0xC) & 0xFFDF);
    g.st16(fp + 0xC, flags);
    if (!(flags & 4))
    {
        if (!(flags & 0x10))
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
            g.st16(fp + 0xC, static_cast<uint16_t>(now & 0xFFF7));
        }
        g.st16(fp + 0xC, static_cast<uint16_t>(g.ld16(fp + 0xC) | 4));
    }
    if (g.ld32(fp + 0x30) != 0)
    {
        if (!(static_cast<int32_t>(g.ld32(fp + 4)) < static_cast<int32_t>(g.ld32(fp + 0x34))))
        {
            jal(rdram, ctx, runtime, 0x3218E8u, {1u, 0x6B2350u, 0x44u});
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        const uint32_t p = g.ld32(fp);
        g.st32(fp, p - 1);
        g.st8(p - 1, static_cast<uint8_t>(c));
        g.st32(fp + 4, g.ld32(fp + 4) + 1);
        ret(ctx, c);
        return;
    }
    const uint32_t base = g.ld32(fp + 0x10);
    if (base != 0 && base < g.ld32(fp) && g.ld8(g.ld32(fp) - 1) == c)
    {
        const uint32_t p = g.ld32(fp);
        const uint32_t r = g.ld32(fp + 4);
        g.st32(fp, p - 1);
        g.st32(fp + 4, r + 1);
        ret(ctx, c);
        return;
    }
    const uint32_t r = g.ld32(fp + 4), p = g.ld32(fp);
    g.st32(fp + 4, 1);
    g.st32(fp + 0x3C, r);
    g.st32(fp + 0x38, p);
    g.st32(fp + 0x30, fp + 0x40);
    g.st32(fp + 0x34, 3);
    g.st32(fp, fp + 0x42);
    g.st8(fp + 0x42, static_cast<uint8_t>(c));
    ret(ctx, c);
}
