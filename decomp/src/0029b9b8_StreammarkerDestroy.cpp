// 0x29B9B8 StreammarkerDestroy(marker, flags) (libio streammarker destructor): unlinks it (0x29D450) and, with bit 0
// of flags, frees it (0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B9B8, StreammarkerDestroy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t marker = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x29D450u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {marker});
    ctx->pc = reg(ctx, 31);
}
