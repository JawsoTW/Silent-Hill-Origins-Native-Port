// 0x25D780 CallPlugin7A00With25E578(obj, base): 0x25E578(the word at base + the offset at gp - 0x7A00, obj) when that word is set; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D780, CallPlugin7A00With25E578, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t at = arg(ctx, 1) + g.ld32(reg(ctx, 28) - 0x7A00u);
    const uint32_t value = g.ld32(at);
    setReg(ctx, 5, at);
    setReg(ctx, 4, value);
    setReg(ctx, 2, obj);
    if (value != 0)
        call(rdram, ctx, runtime, 0x25E578u, {value, obj});
    return ret(ctx, obj);
}
