// 0x2626D8 ResetScalesIfFlag20(obj): when flag 0x20 is set at +8 of the current object (0x730FCC), runs 0x262460
// ResetScaleIfFlag2 over 0x25C0F0 (with 0) and returns 0x25C170(obj's +8, 0x262460, 0); else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2626D8, ResetScalesIfFlag20, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t current = g.ld32(0x730FCCu);
    const uint32_t flag = g.ld32(current + 8u) & 0x20u;
    const uint32_t list = g.ld32(arg(ctx, 0) + 8u);
    setReg(ctx, 5, 0x730000u);
    setReg(ctx, 3, current);
    if (flag == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x25C0F0u, {0x262460u, 0});
    call(rdram, ctx, runtime, 0x25C170u, {list, 0x262460u, 0});
    ctx->pc = reg(ctx, 31);
}
