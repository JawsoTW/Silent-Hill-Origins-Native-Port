// 0x2FEF98 DecodeSlice (dec): clears the slot index +0x820 and +0x824, then decodes macroblocks with 0x2FF1D8(dec, count) (width *
// height +0x13C * +0x140, halved for a field picture, +0x184 not 3) while it answers 1 or 3; flushes the IPU twice (0x300698); while
// the IPU FIFO (0x1000B020) holds data and the IPU is not busy (bit 14 of 0x10002010), feeds it (0x2F9A20 with [+0x868], unless the
// DMA 0x1000B420 runs or 0x1000B400 bit 8 is set) until +0x878 reports an error (0x2FDC08, returns 0); keeps the bitstream top
// (0x10002030, +0x848) and the bits left in its word (+0x84C, 32 unless the top is valid); a busy IPU is reset (0x2FDCA8) and an
// error flag +0x878 then returns 4 (else counts as 2); waits for the IPU, finishes the picture (0x2FED78) on a 0 answer and reports
// 0x6B0850 through 0x2FDD70 on 1 or 2; returns 1 for 0, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2FEF98, DecodeSlice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t dec = arg(ctx, 0);
    const uint32_t kIpuCtrl = 0x10002010u, kIpuBp = 0x10002020u, kIpuTop = 0x10002030u;
    const uint32_t kFifo = 0x1000B020u, kDmaChcr = 0x1000B400u, kDmaQwc = 0x1000B420u;
    g.st32(dec + 0x820, 0);
    uint32_t count = g.ld32(dec + 0x13C) * g.ld32(dec + 0x140);
    g.st32(dec + 0x824, 0);
    if (g.ld32(dec + 0x184) != 3)
        count = static_cast<uint32_t>(static_cast<int32_t>(count) >> 1);
    uint32_t state;
    do
        state = jal(rdram, ctx, runtime, 0x2FF1D8u, {dec, count});
    while (state == 1 || state == 3);
    jal(rdram, ctx, runtime, 0x300698u, {dec});
    jal(rdram, ctx, runtime, 0x300698u, {dec});
    bool ok = true;
    if (g.ld32(kFifo) != 0 && !(g.ld32(kIpuCtrl) & 0x4000))
    {
        do
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
            if (g.ld32(kDmaQwc) == 0 && !(g.ld32(kDmaChcr) & 0x100))
                jal(rdram, ctx, runtime, 0x2F9A20u, {g.ld32(dec + 0x868)});
            if (g.ld32(dec + 0x878) != 0)
            {
                jal(rdram, ctx, runtime, 0x2FDC08u);
                ret(ctx, 0);
                return;
            }
        } while (g.ld32(kFifo) != 0 && !(g.ld32(kIpuCtrl) & 0x4000));
    }
    const uint32_t bp = g.ld32(kIpuBp);
    const uint64_t top = g.ldu64(kIpuTop);
    g.st32(dec + 0x848, static_cast<uint32_t>(top));
    const uint32_t used = bp & 0x1F;
    g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : used != 0 ? 32 - used : 0u);
    if (g.ld32(kIpuCtrl) & 0x4000)
    {
        jal(rdram, ctx, runtime, 0x2FDCA8u, {dec});
        ok = false;
    }
    if (!ok)
    {
        if (g.ld32(dec + 0x878) != 0)
        {
            ret(ctx, 4);
            return;
        }
        state = 2;
    }
    while ((g.ld32(0x1000D400u) >> 8) & 1)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    if (state == 0)
        jal(rdram, ctx, runtime, 0x2FED78u, {dec, g.ld32(dec + 0x820) == 0 ? 1u : 0u});
    if (state - 1 < 2)
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0850u});
    ret(ctx, state == 0 ? 1u : 0u);
}
