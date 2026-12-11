// 0x252C48 Close252D90And252998(obj): 0x252D90(obj), 0x252998(obj), then clears the word at 0x735618; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252C48, Close252D90And252998, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x252D90u);
    call(rdram, ctx, runtime, 0x252998u, {obj});
    setReg(ctx, 3, 0x730000u);
    g.st32(0x735618u, 0);
    return ret(ctx, obj);
}
