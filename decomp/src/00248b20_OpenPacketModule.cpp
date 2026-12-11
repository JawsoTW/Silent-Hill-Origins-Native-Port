// 0x248B20 OpenPacketModule(): does nothing (returns 0) when already open (gp-0x7AE8). Otherwise opens the DMA
// channel 0x2497E0(gp-0x7AF0) into gp-0x7AE4 and creates the packet free list 0x24C338(0x34, gp-0x7AE0, 4,
// gp-0x7ADC, 0x704180, 0x40409) into the engine-globals word at the offset in 0x6B4190. If the list failed, closes
// the channel (0x249750) and returns 0. Else stores gp-0x7AEC at block +0x38, sets up the list at block +4
// (0x2498C8), marks the module open, clears block +0x30 / +0x34 and returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x248B20, OpenPacketModule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint32_t gp = reg(ctx, 28);
    if (g.ld32(gp - 0x7AE8u) != 0)
        return ret(ctx, 0);
    const uint32_t channel = call(rdram, ctx, runtime, 0x2497E0u, {g.ld32(gp - 0x7AF0u)});
    const uint64_t okc = reg64(ctx, 2);
    g.st32(gp - 0x7AE4u, channel);
    if (okc == 0)
        return ret(ctx, 0);
    const uint32_t list = call(rdram, ctx, runtime, 0x24C338u,
                               {0x34, g.ld32(gp - 0x7AE0u), 4, g.ld32(gp - 0x7ADCu), 0x704180u, 0x40409u});
    const uint64_t okl = reg64(ctx, 2);
    const uint32_t offset = g.ld32(0x6B4190u);
    const uint32_t block = offset + rw_engine::kGlobals;
    setReg(ctx, 5, offset);
    setReg(ctx, 3, block);
    g.st32(block, list);
    if (okl == 0)
    {
        call(rdram, ctx, runtime, 0x249750u, {g.ld32(gp - 0x7AE4u)});
        g.st32(gp - 0x7AE4u, 0);
        return ret(ctx, 0);
    }
    const uint32_t v = g.ld32(gp - 0x7AECu);
    setReg(ctx, 2, v);
    g.st32(block + 0x38, v);
    call(rdram, ctx, runtime, 0x2498C8u, {offset + rw_engine::kGlobals + 4});
    const uint32_t block2 = g.ld32(0x6B4190u) + rw_engine::kGlobals;
    g.st32(gp - 0x7AE8u, 1);
    setReg(ctx, 3, block2);
    g.st32(block2 + 0x30, 0);
    g.st32(block2 + 0x34, 0);
    ret(ctx, 1);
}
