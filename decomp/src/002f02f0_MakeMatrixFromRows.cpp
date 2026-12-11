// 0x2F02F0 MakeMatrixFromRows (m, src): builds a 4x4 matrix from the three 2-float rows and the 2-float position at src + 8 (z column and
// the third row cleared), then returns 0x24B650(m, src)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)

PS2X_DECOMP(0x2F02F0, MakeMatrixFromRows, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t rows = src + 8;
    g.st32(m + 0x00, g.ld32(rows + 0x0));
    const uint32_t r01 = g.ld32(rows + 0x4);
    g.st32(m + 0x08, 0);
    g.st32(m + 0x04, r01);
    g.st32(m + 0x10, g.ld32(rows + 0x8));
    const uint32_t r11 = g.ld32(rows + 0xC);
    g.st32(m + 0x18, 0);
    g.st32(m + 0x14, r11);
    g.st32(m + 0x20, 0);
    g.st32(m + 0x24, 0);
    g.st32(m + 0x28, 0);
    const uint32_t px = g.ld32(rows + 0x10);
    g.st32(m + 0x30, px);
    const uint32_t py = g.ld32(rows + 0x14);
    g.st32(m + 0x38, 0);
    g.st32(m + 0x34, py);
    ctx->f[0] = fbits(px);
    ctx->f[1] = fbits(py);
    jal(rdram, ctx, runtime, 0x24B650u, {m, src});
    retVoid(ctx);
}
