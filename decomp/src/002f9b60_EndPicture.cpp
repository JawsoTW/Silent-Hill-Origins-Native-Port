// 0x2F9B60 EndPicture (dec): in mode 3 with an error pending (+0x130), reports 0x6B0678 (0x2FDD70) and clears it; picks the output by the
// mode (+0x184): 2 = +0x1F0, 1 = +0x1E0, 3 = +0x1D0, others +0x1D0 after reporting 0x6B0698; r = 0x2FEF98(dec), and when
// it is set the output's +0x28 = 1; returns r
#include "decomp_d.h"

PS2X_DECOMP(0x2F9B60, EndPicture, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    uint32_t mode = g.ld32(dec + 0x184);
    if (mode == 3 && g.ld32(dec + 0x130) != 0)
    {
        jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0678u});
        g.st32(dec + 0x130, 0);
        mode = g.ld32(dec + 0x184);
    }
    uint32_t out;
    if (mode == 2)
        out = g.ld32(dec + 0x1F0);
    else if (mode == 1)
        out = g.ld32(dec + 0x1E0);
    else
    {
        out = g.ld32(dec + 0x1D0);
        if (mode != 3)
            jal(rdram, ctx, runtime, 0x2FDD70u, {dec, 0x6B0698u});
    }
    jal(rdram, ctx, runtime, 0x2FEF98u, {dec});
    if (reg64(ctx, 2) != 0)
        g.st32(out + 0x28, 1);
    retVoid(ctx);
}
