// 0x29C7B8 FilebufReleaseBuffer(fb) (C++ library): if flag 0x100 of fb's first word is set, 0x29C698(fb) first;
// then frees the buffer at +0x24 (0x315218) and clears +0x28, +0x24 and +0x2C. Returns what the free returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C7B8, FilebufReleaseBuffer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0);
    const uint32_t flagged = g.ld32(fb) & 0x100u;
    setReg(ctx, 2, flagged);
    if (flagged != 0)
        call(rdram, ctx, runtime, 0x29C698u);
    call(rdram, ctx, runtime, 0x315218u, {g.ld32(fb + 0x24u)});
    g.st32(fb + 0x28u, 0);
    g.st32(fb + 0x24u, 0);
    g.st32(fb + 0x2Cu, 0);
    ctx->pc = reg(ctx, 31);
}
