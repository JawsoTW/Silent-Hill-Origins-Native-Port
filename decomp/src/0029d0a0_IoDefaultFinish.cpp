// 0x29D0A0 IoDefaultFinish(fp) (C++ library, libio _IO_default_finish): frees the buffer (+0x1C, unless flag bit 0
// _IO_USER_BUF is set; 0x315218 free) and clears +0x1C / +0x20, clears every marker's stream pointer (+0x30 list
// {next, sbuf}), frees the save area (+0x24) and clears it, then unlinks the stream (tail call to 0x29C5C0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29D0A0, IoDefaultFinish, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t fp = arg(ctx, 0);
    {
        Frame stackFrame(ctx, 0x20); // the game's stack frame, popped before the jump below
        if (const uint32_t buffer = g.ld32(fp + 0x1Cu); buffer != 0 && (g.ld32(fp) & 1u) == 0)
        {
            call(rdram, ctx, runtime, 0x315218u, {buffer});
            g.st32(fp + 0x20u, 0);
            g.st32(fp + 0x1Cu, 0);
        }
        const uint32_t saveArea = g.ld32(fp + 0x24u);
        for (uint32_t marker = g.ld32(fp + 0x30u); marker != 0; marker = g.ld32(marker))
            g.st32(marker + 4u, 0);
        if (saveArea != 0)
        {
            call(rdram, ctx, runtime, 0x315218u, {saveArea});
            g.st32(fp + 0x24u, 0);
        }
    }
    call(rdram, ctx, runtime, 0x29C5C0u, {fp}); // the game jumps there: it returns straight to our caller
    ctx->pc = reg(ctx, 31);
}
