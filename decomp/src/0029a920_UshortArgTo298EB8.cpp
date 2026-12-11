// 0x29A920 UshortArgTo298EB8(...): C++ library, ostream operator<<(unsigned short): keeps the low 16 bits of argument register 5, then calls 0x298EB8 with the arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A920, UshortArgTo298EB8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, reg(ctx, 5) & 0xFFFFu);
    call(rdram, ctx, runtime, 0x298EB8u);
    ctx->pc = reg(ctx, 31);
}
