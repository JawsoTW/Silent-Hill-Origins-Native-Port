// 0x29BE80 CharArgTo29E550(...): C++ library, a streambuf wrapper taking a char: sign-extends the low 8 bits of argument register 5, then calls 0x29E550 with the arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BE80, CharArgTo29E550, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 5)))));
    call(rdram, ctx, runtime, 0x29E550u);
    ctx->pc = reg(ctx, 31);
}
