// 0x2FF1D8 DecodeSliceMacroblocks (dec, count): the slice header (0x301858 with the macroblock address and increment on the stack, its
// non-zero answer returned), then for each macroblock below count: clears the slot's +0x6DC, flushes the IPU (0x300698), feeds it
// while its FIFO holds data (as DecodeSlice; an error stops it with 0x2FDC08), keeps the bitstream top and bits left; a busy IPU is
// reset (0x2FDCA8) and returns 4 with an error flag +0x878, else 2; an increment of 0 reads the next one (0x300570 with 23 bits
// gone or +0x12C set: 3; 0x300028; +0x12C set: 1); past count reports 0x6B0870 (0x2FDD70) and returns 2; a skipped macroblock
// (increment above 1) is set up by 0x3006D8, a coded one decodes its modes with 0x2FFAD0 (0 answer: 1); then SetupMacroblock
// (0x2FE6A0, 0 answer: 2), after the first one 0x2FED78 for the other slot; the address goes up, the slot flips and the increment
// goes down; +0x12C is cleared on each early end
#include "decomp_d.h"

PS2X_DECOMP(0x2FF1D8, DecodeSliceMacroblocks, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xE0);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0);
    const int32_t count = static_cast<int32_t>(arg(ctx, 1));
    const uint32_t address = sp + 0x40, increment = sp + 0x44, type = sp + 0x48, motion = sp + 0x4C, dct = sp + 0x50;
    const uint32_t vectors = sp, fields = sp + 0x20, select = sp + 0x30;
    const uint32_t kIpuCtrl = 0x10002010u, kFifo = 0x1000B020u, kDmaChcr = 0x1000B400u, kDmaQwc = 0x1000B420u;
    g.st32(address, 0);
    g.st32(increment, 0);
    const uint32_t header = jal(rdram, ctx, runtime, 0x301858u, {dec, static_cast<uint32_t>(count), address, increment, vectors});
    if (header != 0)
    {
        ret(ctx, header);
        return;
    }
    const auto end = [&](uint32_t v) {
        g.st32(dec + 0x12C, 0);
        ret(ctx, v);
    };
    g.st32(dec + 0x12C, 0);
    while (static_cast<int32_t>(g.ld32(address)) < count)
    {
        g.st32(dec + 0x6DC + g.ld32(dec + 0x820) * 0x140, 0);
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
                    ok = false;
                    break;
                }
            } while (g.ld32(kFifo) != 0 && !(g.ld32(kIpuCtrl) & 0x4000));
        }
        if (ok)
        {
            const uint32_t bp = g.ld32(0x10002020u);
            const uint64_t top = g.ldu64(0x10002030u);
            g.st32(dec + 0x848, static_cast<uint32_t>(top));
            const uint32_t used = bp & 0x1F;
            g.st32(dec + 0x84C, static_cast<int64_t>(top) >= 0 ? 32u : used != 0 ? 32 - used : 0u);
            if (g.ld32(kIpuCtrl) & 0x4000)
            {
                jal(rdram, ctx, runtime, 0x2FDCA8u, {dec});
                ok = false;
            }
        }
        if (!ok)
        {
            ret(ctx, g.ld32(dec + 0x878) != 0 ? 4u : 2u);
            return;
        }
        if (g.ld32(increment) == 0)
        {
            // the next macroblock address increment
            if (jal(rdram, ctx, runtime, 0x300570u, {dec, 0x17}) == 0 || g.ld32(dec + 0x12C) != 0)
                return end(3);
            g.st32(increment, jal(rdram, ctx, runtime, 0x300028u, {dec}));
            if (g.ld32(dec + 0x12C) != 0)
                return end(1);
        }
        if (!(static_cast<int32_t>(g.ld32(address)) < count))
        {
            jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0870u});
            ret(ctx, 2);
            return;
        }
        if (g.ld32(increment) == 1)
        {
            if (jal(rdram, ctx, runtime, 0x2FFAD0u, {dec, type, motion, dct, vectors, fields, select}) == 0)
                return end(1);
        }
        else if (jal(rdram, ctx, runtime, 0x3006D8u, {dec, vectors, motion, fields, type}) == 0)
            return end(2);
        if (jal(rdram, ctx, runtime, 0x2FE6A0u,
                {dec, g.ld32(address), g.ld32(increment), g.ld32(type), g.ld32(motion), vectors, fields, select}) == 0)
            return end(2);
        if (g.ld32(address) != 0)
            jal(rdram, ctx, runtime, 0x2FED78u, {dec, g.ld32(dec + 0x820) ^ 1});
        g.st32(address, g.ld32(address) + 1);
        g.st32(dec + 0x820, g.ld32(dec + 0x820) ^ 1);
        g.st32(increment, g.ld32(increment) - 1);
    }
    ret(ctx, 0);
}
