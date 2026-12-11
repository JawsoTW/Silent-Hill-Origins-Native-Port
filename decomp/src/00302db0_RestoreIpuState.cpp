// 0x302DB0 RestoreIpuState (state): undoes 0x302CC8: restarts DMA from the IPU (MADR / QWC, CHCR | 0x100 through 0x302BD8) when it
// had an address and a count, waits for the IPU, BCLR with the saved bit pointer (BP & 0x7F) and waits again; then,
// with the to-IPU MADR and QWC moved back over the FIFO's saved quadwords (IFC + FP), restarts DMA to the IPU (TADR,
// CHCR | 0x100 through 0x302C50, a tail jump) unless either is 0
#include "decomp_d.h"

PS2X_DECOMP(0x302DB0, RestoreIpuState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t state = arg(ctx, 0);
    const uint32_t bp = g.ld32(state + 0x1C);
    const uint32_t queued = ((bp >> 16) & 3) + ((bp >> 8) & 0xF);
    const uint32_t toQwc = g.ld32(state + 8) + queued;
    const uint32_t toMadr = g.ld32(state) - (queued << 4);
    bool restart;
    {
        const Frame frame(ctx, 0x50);
        const uint32_t fromMadr = g.ld32(state + 0x10);
        setReg(ctx, 5, g.ld32(state));
        setReg(ctx, 6, fromMadr);
        if (fromMadr != 0 && g.ld32(state + 0x14) != 0)
        {
            g.st32(0x1000B010u, fromMadr);
            g.st32(0x1000B020u, g.ld32(state + 0x14));
            jal(rdram, ctx, runtime, 0x302BD8u, {g.ld32(state + 0x18) | 0x100u});
        }
        uint32_t ctrl;
        while (static_cast<int32_t>(ctrl = g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        g.st32(0x10002000u, bp & 0x7F); // BCLR
        while (static_cast<int32_t>(ctrl = g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        setReg(ctx, 2, ctrl);
        setReg(ctx, 3, 0x10002010u);
        restart = toMadr != 0 && toQwc != 0;
        if (restart)
        {
            g.st32(0x1000B410u, toMadr);
            const uint32_t tadr = g.ld32(state + 4);
            g.st32(0x1000B430u, tadr);
            g.st32(0x1000B420u, toQwc);
            setReg(ctx, 2, tadr);
            setReg(ctx, 3, 0x1000B420u);
            setReg(ctx, 4, g.ld32(state + 0xC) | 0x100u);
        }
    }
    if (restart)
    {
        tailJump(ctx, 0x302C50u);
        return;
    }
    retVoid(ctx);
}
