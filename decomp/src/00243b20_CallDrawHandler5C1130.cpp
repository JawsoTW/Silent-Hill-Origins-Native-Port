// 0x243B20 DrawIm2DPrimitive(kind, x, y): for kind 1..6, calls the handler in the table at 0x5C1130 (by kind) with
// (0x6AB5A0 when bit 0 of the byte at gp - 0x7B20 is set, else 0x6AB590, 0, x, y); returns 1.
#include "ps2x_decomp.h"
#include "ps2x_im2d_12411.h" // port 12411

PS2X_DECOMP(0x243B20, DrawIm2DPrimitive, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    if (ps2x_im2d_12411::skipGsPackets()) // port 12411: drawn on the PC from the call already; no GS packet
        return ret(ctx, 1);
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t kind = arg(ctx, 0);
    const bool alt = (g.ld8(reg(ctx, 28) - 0x7B20u) & 1u) != 0;
    const uint32_t target = alt ? 0x6AB5A0u : 0x6AB590u;
    setReg64(ctx, 7, reg64(ctx, 6));
    setReg(ctx, 6, target);
    setReg(ctx, 2, 0x5C0000u);
    if (kind - 1u < 6u)
    {
        const uint32_t at = (kind << 2) + 0x5C1130u;
        const uint32_t fn = g.ld32(at);
        setReg(ctx, 3, at);
        setReg(ctx, 2, fn);
        setReg64(ctx, 6, reg64(ctx, 5));
        setReg(ctx, 4, target);
        setReg(ctx, 5, 0);
        call(rdram, ctx, runtime, fn);
    }
    return ret(ctx, 1);
}
