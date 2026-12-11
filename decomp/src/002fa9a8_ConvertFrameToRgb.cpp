// 0x2FA9A8 ConvertFrameToRgb (dec, frame): sends command 2 to the IPU thread ([dec +0x868], 0x2F99A8), resets a stalled IPU, clears its
// input (BCLR, +0x828 = 1, +0x82C = 0) and flushes the data cache (0x3215A0(0)); feeds the frame's macroblocks ([frame +0], rows * width
// from +0xC / +0x10, 0x18 quadwords each) to the IPU by DMA (0x1000B400), more than 0xFFFF quadwords in 0xFFFF pieces through the
// channel-4 interrupt handler 0x2FAFC8 (added, enabled, removed again); fewer than 0x400 macroblocks are colour-converted here (CSC
// command 0x70000000 | count, output DMA 0x1000B000 to [dec +0xEC], command 4 to the IPU thread, waits), else by 0x2FA7E8; ends with
// command 3 and returns that call's answer
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2FA9A8, ConvertFrameToRgb, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0xD0);
    const uint32_t sp = reg(ctx, 29), dec = arg(ctx, 0), pic = arg(ctx, 1);
    const uint32_t kIpuCmd = 0x10002000u, kIpuCtrl = 0x10002010u;
    const uint32_t blocks = g.ld32(pic + 0xC) * g.ld32(pic + 0x10);
    const auto busyWait = [&] {
        while (static_cast<int32_t>(g.ld32(kIpuCtrl)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    };
    const auto dma = [&](uint32_t chcr, uint32_t addr, uint32_t qwc, uint32_t start) {
        const uint32_t wasOn = jal(rdram, ctx, runtime, 0x326E90u);
        g.st32(chcr + 0x10, addr);
        g.st32(chcr + 0x20, qwc);
        g.st32(chcr, start);
        if (wasOn != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
    };
    const uint32_t command = sp;     // a command word for the IPU thread
    const uint32_t transfer = sp + 0x20; // quadwords left, then the address (+4), for the interrupt handler
    g.st32(command, 2);
    jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), command});
    if (g.ld32(kIpuCtrl) & 0x4000)
        g.st32(kIpuCtrl, 0x40000000u);
    const bool here = static_cast<int32_t>(blocks) < 0x400;
    busyWait();
    g.st32(kIpuCmd, 0); // BCLR
    g.st32(dec + 0x828, 1);
    g.st32(dec + 0x82C, 0);
    busyWait();
    jal(rdram, ctx, runtime, 0x3215A0u, {0});
    const uint32_t size = blocks * 0x18;
    g.st32(transfer + 4, g.ld32(pic) & 0x0FFFFFFFu);
    g.st32(transfer, size);
    // colour space conversion of all the macroblocks into [dec +0xEC]
    const auto convert = [&] {
        if (!here)
        {
            jal(rdram, ctx, runtime, 0x2FA7E8u, {dec, g.ld32(dec + 0xEC), blocks});
            return;
        }
        const uint32_t out = g.ld32(dec + 0xEC);
        busyWait();
        dma(0x1000B000u, out & 0x0FFFFFFFu, blocks << 6, 0x100);
        const uint32_t csc = blocks | 0x70000000u;
        g.st32(kIpuCmd, csc);
        const uint32_t kind = csc & 0xF0000000u;
        g.st32(dec + 0x82C, kind);
        g.st32(dec + 0x828, kind == 0x20000000u || kind == 0x30000000u || kind == 0x40000000u ? 0u : 1u);
        g.st32(sp + 0x30, 4);
        jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), sp + 0x30});
        while ((g.ld32(0x1000B000u) >> 8) & 1)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        busyWait();
    };
    if (size > 0xFFFF)
    {
        const uint32_t handler = jal(rdram, ctx, runtime, 0x321040u, {4, 0x2FAFC8u, 0, transfer});
        g.st32(0x1000E010u, 0x10); // D_STAT: channel 4
        jal(rdram, ctx, runtime, 0x321E90u, {4});
        dma(0x1000B400u, g.ld32(transfer + 4), 0xFFFF, 0x101);
        g.st32(transfer + 4, (g.ld32(transfer + 4) + 0xFFFF0u) & 0x0FFFFFFFu);
        g.st32(transfer, g.ld32(transfer) - 0xFFFF);
        convert();
        jal(rdram, ctx, runtime, 0x321E28u, {4});
        jal(rdram, ctx, runtime, 0x321050u, {4, handler});
    }
    else
    {
        dma(0x1000B400u, g.ld32(pic) & 0x0FFFFFFFu, g.ld32(transfer), 0x101);
        g.st32(transfer, 0);
        convert();
    }
    g.st32(command, 3);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F99A8u, {g.ld32(dec + 0x868), command})), retVoid(ctx));
}
