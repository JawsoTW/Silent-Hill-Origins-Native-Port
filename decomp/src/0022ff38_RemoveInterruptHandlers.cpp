// 0x22FF38 RemoveInterruptHandlers(): undoes the handlers a graphics module put in. Turns off the interrupts and
// DMA channel it had turned on (flags at gp-0x7BE2: 0x321E28 DisableIntc(2), gp-0x7BE3: DisableIntc(1), gp-0x7BE4:
// 0x321D58 DisableDmac(2); each flag cleared), then removes its handlers (0x321050 RemoveIntcHandler(2, id at
// gp-0x7BE8), RemoveIntcHandler(1, id at gp-0x7BEC), 0x321020 RemoveDmacHandler(2, id at gp-0x7BF0)), setting
// each id to -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22FF38, RemoveInterruptHandlers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t gp = reg(ctx, 28);
    const uint32_t vblankOn = gp - 0x7BE2u, sbusOn = gp - 0x7BE3u, dmaOn = gp - 0x7BE4u;
    const uint32_t vblankId = gp - 0x7BE8u, sbusId = gp - 0x7BECu, dmaId = gp - 0x7BF0u;
    setReg(ctx, 2, g.ld8(vblankOn)); // v0 keeps the flag unless a call below replaces it
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321E28u, {2u});
        g.st8(vblankOn, 0);
    }
    setReg(ctx, 2, g.ld8(sbusOn)); // v0 keeps the flag unless a call below replaces it
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321E28u, {1u});
        g.st8(sbusOn, 0);
    }
    setReg(ctx, 2, g.ld8(dmaOn)); // v0 keeps the flag unless a call below replaces it
    if (reg64(ctx, 2) != 0)
    {
        call(rdram, ctx, runtime, 0x321D58u, {2u, g.ld32(vblankId)});
        g.st8(dmaOn, 0);
    }
    call(rdram, ctx, runtime, 0x321050u, {2u, g.ld32(vblankId)});
    const uint32_t sbusHandler = g.ld32(sbusId);
    g.st32(vblankId, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x321050u, {1u, sbusHandler});
    const uint32_t dmaHandler = g.ld32(dmaId);
    g.st32(sbusId, 0xFFFFFFFFu);
    call(rdram, ctx, runtime, 0x321020u, {2u, dmaHandler});
    g.st32(dmaId, 0xFFFFFFFFu);
    ctx->pc = reg(ctx, 31);
}
