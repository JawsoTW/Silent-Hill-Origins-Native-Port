// 0x2EB818 SetupStream2EB818 (obj, cfg): when obj +0x40 +0x1394 (the buffer) is set: with cfg +0 set, keeps cfg +8 / +4 (+0x1388 / +0x138C),
// allocates (count * 4 + 0x40) bytes through 0x2DC230(.., 1, 0x3080C) at +0x1394, its 64-byte aligned start at +0x1390,
// cfg +0 at +0x1384, then (when the allocation worked) 0x2E8E00(0, 0, 0, 0x16, 0, 0, count * 8, 0) and the busy word
// gp-0x7364 = 1, returning 1. With cfg +0 clear: 0x2E8E00(0, 0, 0, 0x17, 0, 0, 0, 0), waits (0x3215A0(0)) while the
// busy word is set, frees the buffer (0x2DC200) and clears the fields
#include "decomp_d.h"

PS2X_DECOMP(0x2EB818, SetupStream2EB818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0) + 0x40, cfg = arg(ctx, 1);
    const uint32_t busy = reg(ctx, 28) - 0x7364;
    if (g.ld32(obj + 0x1394) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(cfg) != 0)
    {
        g.st32(obj + 0x1388, g.ld32(cfg + 8));
        const uint32_t count = g.ld32(cfg + 4);
        g.st32(obj + 0x138C, count);
        const uint32_t buf = jal(rdram, ctx, runtime, 0x2DC230u, {(count << 2) + 0x40, 1, 0x3080Cu});
        g.st32(obj + 0x1394, buf);
        g.st32(obj + 0x1390, (buf + 0x3F) & 0xFFFFFFC0u);
        g.st32(obj + 0x1384, g.ld32(cfg));
        if (buf == 0)
        {
            ret(ctx, 0);
            return;
        }
        jal(rdram, ctx, runtime, 0x2E8E00u, {0, 0, 0, 0x16, 0, 0, g.ld32(obj + 0x138C) << 3, 0});
        g.st32(busy, 1);
        ret(ctx, 1);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E8E00u, {0, 0, 0, 0x17, 0, 0, 0, 0});
    while (g.ld32(busy) != 0)
        jal(rdram, ctx, runtime, 0x3215A0u, {0});
    const uint32_t buf = g.ld32(obj + 0x1394);
    g.st32(obj + 0x1388, 0);
    g.st32(obj + 0x138C, 0);
    if (buf != 0)
        jal(rdram, ctx, runtime, 0x2DC200u, {buf});
    g.st32(obj + 0x1384, 0);
    g.st32(obj + 0x1394, 0);
    g.st32(obj + 0x1390, 0);
    if (buf != 0)
        retVoid(ctx); // 0x2DC200's v0
    else
        ret(ctx, 0); // the busy word just read
}
