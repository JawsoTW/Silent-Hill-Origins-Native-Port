// 0x31E1F0 _calloc_r (reent, n, size): newlib _calloc_r: p = _malloc_r(reent, n * size) (0x31D0D8); clears the chunk's usable size (from the
// header word before p): up to 36 bytes word by word (3, 5, 7 or 9 words), more with memset (0x3124F4); returns p
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715

PS2X_DECOMP(0x31E1F0, _calloc_r, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t reent = arg(ctx, 0);
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        const uint32_t n = arg(ctx, 1), each = arg(ctx, 2);
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { return ps2xCalloc9715(h, n, each); }));
        return;
    }
    jal(rdram, ctx, runtime, 0x31D0D8u, {reent, arg(ctx, 1) * arg(ctx, 2)});
    const uint64_t p64 = reg64(ctx, 2);
    const uint32_t p = static_cast<uint32_t>(p64);
    if (p64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t size = (g.ld32(p - 4) & ~3u) - 4;
    if (size < 0x25)
    {
        uint32_t at = p;
        if (size >= 0x14)
        {
            g.st32(p, 0);
            g.st32(p + 4, 0);
            at = p + 8;
            if (size >= 0x1C)
            {
                g.st32(p + 8, 0);
                g.st32(p + 0xC, 0);
                at = p + 0x10;
                if (size >= 0x24)
                {
                    g.st32(p + 0x10, 0);
                    g.st32(p + 0x14, 0);
                    at = p + 0x18;
                }
            }
        }
        g.st32(at, 0);
        g.st32(at + 8, 0);
        g.st32(at + 4, 0);
    }
    else
        jal(rdram, ctx, runtime, 0x3124F4u, {p, 0u, size});
    setReg64(ctx, 2, p64);
    retVoid(ctx);
}
