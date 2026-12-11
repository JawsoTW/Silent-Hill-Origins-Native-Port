// 0x2FAE80 ColourConvertHandler (channel, transfer): the from-IPU DMA interrupt handler (channel 3) for colour conversion:
// acknowledges it (D_STAT = 8) and counts the piece (+0); while the channel or IPU is still busy marks +4 = 1; otherwise starts the next
// 1023-macroblock CSC piece into +0xC (moving it on 0xFFC00 bytes), or on the last piece (+0x10 pieces) the remaining +8 macroblocks
#include "decomp_d.h"

PS2X_DECOMP(0x2FAE80, ColourConvertHandler, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t transfer = arg(ctx, 1);
    g.st32(0x1000E010u, 8);
    g.st32(transfer, g.ld32(transfer) + 1);
    if (g.ld32(0x1000B020u) != 0 || (g.ld32(0x1000B000u) & 0x100) != 0)
    {
        g.st32(transfer + 4, 1);
        ctx->cop0_status |= 0x10000; // sync; ei
        ret(ctx, 0);
        return;
    }
    const int32_t lastPiece = (int32_t)g.ld32(transfer + 0x10) - 1;
    if ((int32_t)g.ld32(transfer) < lastPiece)
    {
        g.st32(0x1000B010u, g.ld32(transfer + 0xC)); // D3_MADR
        g.st32(0x1000B020u, 0xFFC0);                 // D3_QWC: 1023 macroblocks
        g.st32(0x1000B000u, 0x100);                  // D3_CHCR: start
        g.st32(0x10002000u, 0x700003FFu);            // IPU_CMD: CSC 1023
        g.st32(transfer + 0xC, (g.ld32(transfer + 0xC) + 0xFFC00u) & 0x0FFFFFFFu);
    }
    else if ((int32_t)g.ld32(transfer) == lastPiece)
    {
        const uint32_t pieces = g.ld32(transfer);
        g.st32(transfer + 8, g.ld32(transfer + 8) - pieces * 1023);
        g.st32(0x1000B010u, g.ld32(transfer + 0xC));
        g.st32(0x1000B020u, g.ld32(transfer + 8) << 6);
        g.st32(0x1000B000u, 0x100);
        g.st32(0x10002000u, g.ld32(transfer + 8) | 0x70000000u);
    }
    ctx->cop0_status |= 0x10000; // sync; ei
    ret(ctx, 0);
}
