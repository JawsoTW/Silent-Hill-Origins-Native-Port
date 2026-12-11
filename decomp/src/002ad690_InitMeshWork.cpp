// 0x2AD690 InitMeshWork (out, src, arg, scale f12): sets up a work record for src: +0 = 0x2AD018(src, arg, 0), +4 = 0x2B2A38(out, src,
// scale), +0x10 = src's +0x24 count n with two n-word buffers from the alloc hook at 0x7310D0 (flags 0x30900) at +8 and +0x14
// (+0xC = 0), +0x18 = src's +4 count m with m 8-byte entries from the hook at 0x7310DC (align 8) at +0x1C, all cleared; returns out
#include "decomp_d.h"

PS2X_DECOMP(0x2AD690, InitMeshWork, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t out64 = reg64(ctx, 4);
    const uint32_t out = static_cast<uint32_t>(out64), src = arg(ctx, 1), extra = arg(ctx, 2);
    const float scale = ctx->f[12];
    g.st32(out, jal(rdram, ctx, runtime, 0x2AD018u, {src, extra, 0}));
    ctx->f[12] = scale;
    const uint32_t props = jal(rdram, ctx, runtime, 0x2B2A38u, {out, src});
    const uint32_t hooks = 0x730FC8u;
    const uint32_t n = g.ld32(src + 0x24);
    g.st32(out + 0xC, 0);
    g.st32(out + 0x10, n);
    g.st32(out + 4, props);
    g.st32(out + 8, jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {n << 2, 0x30900u}));
    setReg(ctx, 6, g.ld32(hooks + 0x108)); // the game calls through a2 here
    const uint32_t second = jal(rdram, ctx, runtime, g.ld32(hooks + 0x108), {n << 2, 0x30900u});
    const uint32_t m = g.ld32(src + 4);
    g.st32(out + 0x18, m);
    g.st32(out + 0x14, second);
    setReg(ctx, 7, g.ld32(hooks + 0x114)); // and through a3 here
    const uint32_t entries = jal(rdram, ctx, runtime, g.ld32(hooks + 0x114), {m, 8, 0x30900u});
    const uint32_t count = g.ld32(src + 4);
    g.st32(out + 0x1C, entries);
    if (count != 0)
    {
        // the game's loop is unrolled by four: the count's remainder first (one entry when the count is negative), then groups of four
        uint32_t i = 0;
        const uint32_t first = static_cast<int32_t>(count) <= 0 ? 1u : (count & 3);
        for (; i < first; ++i)
        {
            g.st32(entries + i * 8, 0);
            g.st32(entries + i * 8 + 4, 0);
        }
        for (; i < count; i += 4)
            for (uint32_t k = 0; k < 4; ++k)
            {
                g.st32(entries + (i + k) * 8, 0);
                g.st32(entries + (i + k) * 8 + 4, 0);
            }
    }
    setReg64(ctx, 2, out64);
    retVoid(ctx);
}
