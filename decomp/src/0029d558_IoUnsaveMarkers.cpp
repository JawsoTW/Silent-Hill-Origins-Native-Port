// 0x29D558 IoUnsaveMarkers(fp) (C++ library, libio _IO_unsave_markers): drops the stream's markers (+0x30) and, if
// it has a save area (+0x24), frees it (tail call to 0x29C7B8 _IO_free_backup_area).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D558, IoUnsaveMarkers, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    if (g.ld32(fp + 0x30u) != 0)
        g.st32(fp + 0x30u, 0);
    setReg(ctx, 2, g.ld32(fp + 0x24u));
    if (reg64(ctx, 2) != 0)
        call(rdram, ctx, runtime, 0x29C7B8u); // the game jumps there: it returns straight to our caller
    ctx->pc = reg(ctx, 31);
}
