// 0x29B948 SetErrnoEioAndFail() (C++ library): sets errno (0x312268 __errno) to 5 (EIO) and returns -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B948, SetErrnoEioAndFail, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x312268u);
    g.st32(reg(ctx, 2), 5);
    setReg(ctx, 3, 5);
    return ret(ctx, 0xFFFFFFFFu);
}
