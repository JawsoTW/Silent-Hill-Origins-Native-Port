// 0x321840 WaitVSyncFlagged (): SetVSyncFlag(&flag, &data) (0x321690, syscall 0x73) on a stack flag set to 0, clears INTC
// VBLANK start (0x1000F000 bit 2) with interrupts off, waits for that bit or the flag, clears it again; returns the
// 64-bit data the kernel left
#include "decomp_d.h"

PS2X_DECOMP(0x321840, WaitVSyncFlagged, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint32_t flag = frame.at(0), data = frame.at(0) | 8;
    g.st32(flag, 0);
    jal(rdram, ctx, runtime, 0x321690u, {flag, data});
    jal(rdram, ctx, runtime, 0x326E90u);
    setReg(ctx, 4, 4);
    g.st32(0x1000F000u, 4); // sync
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    while ((g.ld32(0x1000F000u) & 4) == 0 && g.ld32(flag) == 0)
    {
        pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
    }
    jal(rdram, ctx, runtime, 0x326E90u);
    setReg(ctx, 3, 4);
    setReg(ctx, 1, 0x10010000u);
    g.st32(0x1000F000u, 4); // sync
    if (reg64(ctx, 2) != 0)
        jal(rdram, ctx, runtime, 0x326EE0u);
    setReg64(ctx, 2, g.ld64(data));
    retVoid(ctx);
}
