// 0x29C0F0 IoSetg(fp, eback, gptr, egptr) (libio setg): leaves the backup area first when in it (flag 0x100,
// 0x29C7B8), then sets the get pointers: +0xC = eback, +4 = gptr, +8 = egptr.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C0F0, IoSetg, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t fp = arg(ctx, 0), eback = arg(ctx, 1), gptr = arg(ctx, 2), egptr = arg(ctx, 3);
    const uint32_t backup = g.ld32(fp) & 0x100u;
    setReg(ctx, 2, backup);
    if (backup != 0)
        call(rdram, ctx, runtime, 0x29C7B8u);
    g.st32(fp + 8u, egptr);
    g.st32(fp + 0xCu, eback);
    g.st32(fp + 4u, gptr);
    ctx->pc = reg(ctx, 31);
}
