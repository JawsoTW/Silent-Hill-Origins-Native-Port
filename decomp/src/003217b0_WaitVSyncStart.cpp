// 0x3217B0 WaitVSyncStart (): clears the INTC VBLANK-start flag (INTC_STAT 0x1000F000 bit 2) with interrupts off, waits for it to
// be set again, then clears it again (interrupts back on each time when they were; the last through a tail jump)
#include "decomp_d.h"

PS2X_DECOMP(0x3217B0, WaitVSyncStart, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    {
        const Frame frame(ctx, 0x10);
        jal(rdram, ctx, runtime, 0x326E90u);
        setReg(ctx, 4, 4);
        g.st32(0x1000F000u, 4); // sync
        if (reg64(ctx, 2) != 0)
            jal(rdram, ctx, runtime, 0x326EE0u);
        while ((g.ld32(0x1000F000u) & 4) == 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        jal(rdram, ctx, runtime, 0x326E90u);
        g.st32(0x1000F000u, 4); // sync
        setReg(ctx, 3, 0x1000F000u);
        setReg(ctx, 4, 4);
    }
    if (reg64(ctx, 2) != 0)
    {
        tailJump(ctx, 0x326EE0u);
        return;
    }
    retVoid(ctx);
}
