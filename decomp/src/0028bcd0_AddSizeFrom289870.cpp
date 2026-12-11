// 0x28BCD0 AddSizeFrom289870(x, unused, total {sum, item}): total->sum += 0x289870(x, total->item); returns x.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x28BCD0, AddSizeFrom289870, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t x = arg(ctx, 0), total = arg(ctx, 2);
    setReg(ctx, 5, g.ld32(total + 4u));
    call(rdram, ctx, runtime, 0x289870u);
    const uint32_t sum = g.ld32(total) + reg(ctx, 2);
    g.st32(total, sum);
    setReg(ctx, 3, sum);
    return ret(ctx, x);
}
