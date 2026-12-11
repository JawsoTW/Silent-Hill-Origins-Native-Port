// 0x24F928 ResetGraphicsPaths24F928(): resets VIF1, VIF0 (their FBRST registers) and the GIF (GIF_CTRL), then
// VU1 and VU0 (VU0's FBRST control register, bits 9 and 1), then 0x2945F0 (the libgraph path reset) and
// 0x297358(1) (the DMA reset).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24F928, ResetGraphicsPaths24F928, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x10);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));
    g.st32(0x10003C10u, 1); // VIF1_FBRST: reset
    g.st32(0x10003810u, 1); // VIF0_FBRST: reset
    g.st32(0x10003000u, 1); // GIF_CTRL: reset
    // PS2RECOMP-QUIRK: the VU reset bits (0x200 VU1, 2 VU0) do nothing in the recompiled runtime; a ctc2 to FBRST
    // keeps only bits 0xC0C, so the register just loses its other bits.
    ctx->vu0_fbrst = (ctx->vu0_fbrst | 0x200u) & 0xC0Cu;
    ctx->vu0_fbrst = (ctx->vu0_fbrst | 2u) & 0xC0Cu;
    call(rdram, ctx, runtime, 0x2945F0u, {});
    call(rdram, ctx, runtime, 0x297358u, {1u});
    setReg64(ctx, 31, ld<uint64_t>(rdram, frame.at(0)));
    ctx->pc = reg(ctx, 31);
}
