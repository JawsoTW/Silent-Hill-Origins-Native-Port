// 0x31DB00 _malloc_trim_r (reent, pad) (newlib): under the malloc lock (0x3155B0 / 0x315610) gives whole 4 KB pages at the top of the heap (the top
// chunk at 0x6870D0) back to the system with sbrk (0x31F6D8) when that leaves pad bytes: extra = ((top size - pad +
// 0xFEF) / 0x1000 - 1) * 0x1000 (64-bit 0x1F6C28 / 0x1F9390); 0 when under a page, when the break is not at the top's end
// or sbrk fails (then the top is resized to the real break when at least 16 bytes, and sbrked_mem 0x6874F8 set from
// 0x6874E0); else the top shrinks by extra, sbrked_mem too, and 1
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715

PS2X_DECOMP(0x31DB00, _malloc_trim_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x60);
    const uint32_t reent = arg(ctx, 0);
    const uint64_t pad = reg64(ctx, 5) & 0xFFFFFFFFull;
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        const uint32_t pad32 = static_cast<uint32_t>(pad);
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, reent, [&](Heap9715 *h) { return ps2xMallocTrim9715(h, pad32); }));
        return;
    }
    const uint32_t topAt = 0x6870D0u, sbrkedAt = 0x6874F8u;
    jal(rdram, ctx, runtime, 0x3155B0u);
    const uint64_t topSize = g.ld32(g.ld32(topAt) + 4) & 0xFFFFFFFCu;
    setReg64(ctx, 4, topSize - pad + 0xFEF);
    setReg(ctx, 5, 0x1000);
    jal(rdram, ctx, runtime, 0x1F6C28u);
    setReg64(ctx, 4, reg64(ctx, 2) - 1);
    setReg(ctx, 5, 0x1000);
    jal(rdram, ctx, runtime, 0x1F9390u);
    const uint64_t extra = reg64(ctx, 2);
    bool trimmed = false;
    if (!(static_cast<int64_t>(extra) < 0x1000))
    {
        jal(rdram, ctx, runtime, 0x31F6D8u, {reent, 0u});
        if (reg64(ctx, 2) == sext(g.ld32(topAt) + static_cast<uint32_t>(topSize)))
        {
            const uint32_t pages = static_cast<uint32_t>(extra);
            jal(rdram, ctx, runtime, 0x31F6D8u, {reent, 0u - pages});
            if (reg64(ctx, 2) != ~0ull)
            {
                g.st32(g.ld32(topAt) + 4, static_cast<uint32_t>(topSize - extra) | 1);
                g.st32(sbrkedAt, g.ld32(sbrkedAt) - pages);
                trimmed = true;
            }
            else
            {
                const uint32_t brk = jal(rdram, ctx, runtime, 0x31F6D8u, {reent, 0u});
                const uint32_t top = g.ld32(topAt);
                const uint32_t size = brk - top;
                if (!(static_cast<int32_t>(size) < 0x10))
                {
                    g.st32(sbrkedAt, brk - g.ld32(0x6874E0u));
                    g.st32(top + 4, size | 1);
                }
            }
        }
    }
    jal(rdram, ctx, runtime, 0x315610u, {reent});
    ret(ctx, trimmed ? 1u : 0u);
}
