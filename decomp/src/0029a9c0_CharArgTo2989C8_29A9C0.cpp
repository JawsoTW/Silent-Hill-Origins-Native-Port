// 0x29A9C0 CharArgTo2989C8_29A9C0(...): C++ library, ostream operator<< of a char type (twin): sign-extends the low 8 bits of argument register 5, then calls 0x2989C8 with the arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A9C0, CharArgTo2989C8_29A9C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 5)))));
    call(rdram, ctx, runtime, 0x2989C8u);
    ctx->pc = reg(ctx, 31);
}
