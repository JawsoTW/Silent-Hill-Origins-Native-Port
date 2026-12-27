// 0x31E2B0 _memalign_r (reent, alignment, bytes) (newlib mallocr.c): alignments up to 16 are plain _malloc_r (0x31D0D8); else nb =
// request2size(bytes), m = _malloc_r(nb + alignment + 16) (0 when that fails) and under the malloc lock (0x3155B0 /
// 0x315610) a misaligned m (0x3299C8 = m % alignment) gives back its leading part (at least 16 bytes) with _free_r
// (0x31D808); a tail of 16 bytes or more is split off and freed too; returns the aligned chunk's memory
#include "decomp_d.h"
#include "ps2x_malloc_9715_glue.h" // port 9715

PS2X_DECOMP(0x31E2B0, _memalign_r, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint64_t reent = reg64(ctx, 4), align = reg64(ctx, 5), bytes = reg64(ctx, 6);
    if (ps2xMalloc9715On()) // port 9715: plain C (native/ps2x_malloc_9715.c)
    {
        ret(ctx, ps2x_malloc_9715::locked(rdram, ctx, runtime, static_cast<uint32_t>(reent),
                                             [&](Heap9715 *h) { return ps2xMemalign9715(h, align, bytes); }));
        return;
    }
    auto call = [&](uint32_t fn, uint64_t a1) {
        setReg64(ctx, 4, reent);
        setReg64(ctx, 5, a1);
        jal(rdram, ctx, runtime, fn);
        return reg64(ctx, 2);
    };
    if (align < 0x11)
    {
        call(0x31D0D8u, bytes);
        retVoid(ctx);
        return;
    }
    const uint64_t alignment = align < 16 ? 16 : align;
    const uint64_t padded = sext(static_cast<uint32_t>(bytes) + 0x13);
    const uint64_t nb = padded < 0x1F ? 0x10 : (padded & ~0xFull);
    const uint64_t m64 = call(0x31D0D8u, sext(static_cast<uint32_t>(nb) + static_cast<uint32_t>(alignment) + 0x10));
    if (m64 == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t m = static_cast<uint32_t>(m64), a32 = static_cast<uint32_t>(alignment);
    uint32_t p = m - 8;
    setReg64(ctx, 4, reent);
    jal(rdram, ctx, runtime, 0x3155B0u);
    setReg64(ctx, 4, m64);
    setReg64(ctx, 5, alignment & 0xFFFFFFFFull);
    jal(rdram, ctx, runtime, 0x3299C8u);
    if (reg64(ctx, 2) != 0)
    {
        uint32_t brk = ((m + a32 - 1) & (0u - a32)) - 8;
        if (!(15 < static_cast<int32_t>(brk - p)))
            brk += a32;
        const uint32_t lead = brk - p;
        const uint32_t newSize = (g.ld32(p + 4) & ~3u) - lead;
        g.st32(brk + 4, newSize | 1);
        g.st32(brk + newSize + 4, g.ld32(brk + newSize + 4) | 1);
        g.st32(p + 4, (g.ld32(p + 4) & 1) | lead);
        call(0x31D808u, m64);
        p = brk;
    }
    const uint64_t size = sext(g.ld32(p + 4) & ~3u);
    const int64_t remainder = size < nb ? -static_cast<int64_t>(static_cast<uint32_t>(nb - size))
                                        : static_cast<int64_t>(static_cast<uint32_t>(size - nb));
    if (!(remainder < 16))
    {
        const uint32_t rest = p + static_cast<uint32_t>(nb);
        g.st32(rest + 4, static_cast<uint32_t>(remainder) | 1);
        g.st32(p + 4, (g.ld32(p + 4) & 1) | static_cast<uint32_t>(nb));
        call(0x31D808u, sext(rest + 8));
    }
    setReg64(ctx, 4, reent);
    jal(rdram, ctx, runtime, 0x315610u);
    ret(ctx, p + 8);
}
