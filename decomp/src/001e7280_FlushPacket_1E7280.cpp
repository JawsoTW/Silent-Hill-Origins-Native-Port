// 0x1E7280 FlushEffectPacket(keep): closes the GS packet being built: n = qwords from the start *0x33E774 to the
// cursor *0x33E76C (which is cleared; without keep and with a DMA tag pending it is saved at *0x33E768 first); the
// start gets the GIF tag (n-1 | EOP | 1 << 60, A+D reg 0xE). With a pending DMA tag (*0x33E77C) that tag becomes
// qwords-since-*0x33E778 | 0xF0000000 (and is cleared), the words at *0x33E778 get {0, 0, 0, 0x50000000 | n};
// otherwise room for n qwords is asked from 0x22EF58(0x80000000, n) and the packet copied to the DMA cursor
// *0x6B412C, which moves on.
#include "ps2x_decomp.h"
#include "ps2x_fx_12412.h" // port 12412

PS2X_DECOMP(0x1E7280, FlushEffectPacket, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t keep = reg64(ctx, 4);
    const uint32_t kCur = 0x33E76Cu, kStart = 0x33E774u, kMark = 0x33E778u, kTag = 0x33E77Cu;
    const uint32_t cur = g.ld32(kCur);
    const uint32_t n = (cur - g.ld32(kStart)) >> 4;
    const uint32_t sinceMark = (cur - g.ld32(kMark)) >> 4;
    if (g.ld32(kTag) != 0 && keep == 0)
        g.st32(0x33E768u, cur);
    g.st32(kCur, 0);
    g.st64(g.ld32(kStart), static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>((n - 1u) | 0x8000u))) | (1ull << 60));
    g.st64(g.ld32(kStart) + 8u, 0xEu);
    const uint32_t tag = g.ld32(kTag);
    setReg(ctx, 7, cur);
    setReg(ctx, 8, 0x340000u);
    setReg(ctx, 9, 0x340000u);
    setReg(ctx, 10, sinceMark);
    setReg(ctx, 11, 0x340000u);
    setReg(ctx, 3, g.ld32(kStart));
    if (tag != 0)
    {
        g.st64(tag, static_cast<uint64_t>(sinceMark) | 0xFFFFFFFFF0000000ull);
        g.st64(g.ld32(kTag) + 8u, 0);
        g.st32(g.ld32(kMark), 0);
        g.st32(g.ld32(kMark) + 4u, 0);
        g.st32(g.ld32(kMark) + 8u, 0);
        const uint32_t mark = g.ld32(kMark);
        setReg(ctx, 3, mark);
        g.st32(mark + 0xCu, 0x50000000u | n);
        setReg(ctx, 2, g.ld32(kMark));
        setReg(ctx, 4, 0x50000000u | n);
        setReg(ctx, 6, tag);
        g.st32(kTag, 0);
        retVoid(ctx);
        return;
    }
    setReg(ctx, 6, 0);
    setReg64(ctx, 4, 0xFFFFFFFF80000000ull);
    setReg(ctx, 5, n);
    if (ps2x_fx_12412::skipEffectPacketCopy()) // port 12412: the PC draws the effect from its settings; no copy for the GS
    {
        setReg(ctx, 2, 0x6B0000u); // (as when the driver has no room)
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x22EF58u, {});
    const uint64_t ok = reg64(ctx, 2);
    setReg(ctx, 2, 0x6B0000u);
    if (ok == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t src = g.ld32(kStart), dst = g.ld32(0x6B412Cu);
    for (uint32_t k = n; k != 0; --k, src += 16u, dst += 16u)
    {
        const uint64_t lo = g.ld64(src), hi = g.ld64(src + 8u);
        g.st64(dst, lo);
        g.st64(dst + 8u, hi);
        std::memcpy(&ctx->r[2], &lo, 8);
        std::memcpy(reinterpret_cast<uint8_t *>(&ctx->r[2]) + 8, &hi, 8);
    }
    g.st32(0x6B412Cu, dst);
    setReg(ctx, 3, dst);
    retVoid(ctx);
}
