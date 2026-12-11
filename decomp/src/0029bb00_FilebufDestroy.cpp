// 0x29BB00 FilebufDestroy(fb, flags): puts the base vtable 0x6ADA40 back at +0x28, frees the buffer at +0x20
// (0x202350) when there is one and, with bit 0 of flags, frees fb itself (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BB00, FilebufDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t fb = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(fb + 0x28u, 0x6ADA40u);
    const uint32_t buffer = g.ld32(fb + 0x20u);
    setReg(ctx, 2, 0x6ADA40u);
    setReg(ctx, 4, buffer);
    if (buffer != 0)
        call(rdram, ctx, runtime, 0x202350u);
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1u));
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {fb});
    ctx->pc = reg(ctx, 31);
}
