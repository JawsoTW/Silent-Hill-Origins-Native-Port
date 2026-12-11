// 0x1AB820 Delay_ClearField80(obj): a short busy-wait loop (8 rounds of nops), then obj+0x80 = 0; returns obj (the
// whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB820, Delay_ClearField80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.st32(arg(ctx, 0) + 0x80u, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
