// 0x23A4C8 InitOnce22FD98(): the first time (flag at gp - 0x7BB4 clear) runs 0x22FD98(), sets the flag and returns 1;
// afterwards returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A4C8, InitOnce22FD98, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t flag = reg(ctx, 28) - 0x7BB4u;
    if (g.ld32(flag) != 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x22FD98u);
    setReg(ctx, 3, 1);
    g.st32(flag, 1);
    return ret(ctx, 1);
}
