// 0x242C58 DrawIm2DTriangle(vertices, unused, i0, i1, i2): calls 0x242A90 with the vertex template at 0x6AB5A0
// (when bit 0 of the byte at gp-0x7B20 is set) or 0x6AB590, 0, and the three 64-byte vertices vertices + i0 / i1 /
// i2 * 64. Returns 1.
#include "ps2x_decomp.h"
#include "ps2x_im2d_12411.h" // port 12411

PS2X_DECOMP(0x242C58, DrawIm2DTriangle, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    if (ps2x_im2d_12411::skipGsPackets()) // port 12411: drawn on the PC from the call already; no GS packet
        return ret(ctx, 1);
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10);
    const uint32_t vertices = arg(ctx, 0);
    const uint32_t flags = g.ld8(reg(ctx, 28) - 0x7B20u) & 1;
    setReg(ctx, 2, 0x6B0000);
    setReg(ctx, 3, vertices);
    const uint32_t templ = flags != 0 ? 0x6AB5A0u : 0x6AB590u;
    call(rdram, ctx, runtime, 0x242A90u,
         {templ, 0, vertices + (arg(ctx, 2) << 6), vertices + (arg(ctx, 3) << 6), vertices + (arg(ctx, 4) << 6)});
    ret(ctx, 1);
}
