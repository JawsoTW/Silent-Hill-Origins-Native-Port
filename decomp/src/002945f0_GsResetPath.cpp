// 0x2945F0 GsResetPath() (graphics library): resets the paths to the GS. VIF1: FBRST = 1 (reset), ERR = 2; VU1 reset
// (bit 9 of the VU0 FBRST register vi28, which PS2Recomp keeps masked to bits 0xC0C, so nothing changes there); sends
// the two quadwords at 0x67E780 (a VIF1 init packet) to the VIF1 FIFO 0x10005000; GIF CTRL = 1 (reset).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2945F0, GsResetPath, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t kVif1Fbrst = 0x10003C10u, kVif1Err = 0x10003C20u, kVif1Fifo = 0x10005000u, kGifCtrl = 0x10003000u;
    const uint32_t packet = 0x67E780u;
    g.st32(kVif1Fbrst, 1);
    g.st32(kVif1Err, 2);
    // cfc2 / ctc2 vi28 (FBRST): set the VU1 reset bit, as the recompiler keeps it
    const uint32_t fbrst = (ctx->vu0_fbrst | 0x200u);
    ctx->vu0_fbrst = fbrst & 0x00000C0Cu;
    // the two quadwords, as lq / sq through a0 and v0
    std::memcpy(&ctx->r[4], rdram + packet, 16);
    runtime->Store128(rdram, ctx, kVif1Fifo, ctx->r[4]);
    std::memcpy(&ctx->r[2], rdram + packet + 0x10u, 16);
    runtime->Store128(rdram, ctx, kVif1Fifo, ctx->r[2]);
    g.st32(kGifCtrl, 1);
    setReg64(ctx, 7, 1);
    setReg64(ctx, 5, sext(packet));
    setReg64(ctx, 6, sext(kVif1Fifo));
    setReg64(ctx, 3, sext(kGifCtrl));
    ctx->pc = reg(ctx, 31);
}
