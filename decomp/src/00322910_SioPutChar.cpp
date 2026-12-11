// 0x322910 SioPutChar (c): waits while the SIO ISR (0x1000F130) has bit 15 set, then writes c to SIO_TXFIFO (0x1000F180); returns c
#include "decomp_d.h"

PS2X_DECOMP(0x322910, SioPutChar, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t c = reg64(ctx, 4);
    while ((g.ld32(0x1000F130u) & 0x8000u) != 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    setReg(ctx, 3, 0x1000F180u);
    g.st8(0x1000F180u, static_cast<uint8_t>(c));
    setReg64(ctx, 2, c);
    retVoid(ctx);
}
