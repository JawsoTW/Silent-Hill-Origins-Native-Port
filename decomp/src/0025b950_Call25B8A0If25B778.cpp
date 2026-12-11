// 0x25B950 Call25B8A0If25B778(obj): 0x25B8A0(obj) when 0x25B778(obj) gives non-zero; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B950, Call25B8A0If25B778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x25B778u);
    const bool go = reg64(ctx, 2) != 0;
    setReg(ctx, 2, obj);
    if (go)
        call(rdram, ctx, runtime, 0x25B8A0u, {obj});
    return ret(ctx, obj);
}
