// 0x29A690 CharArgTo29AE78_29A690(...): C++ library, an istream get / getline wrapper taking a char delimiter (twin): sign-extends the low 8 bits of argument register 7, then calls 0x29AE78 with the arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A690, CharArgTo29AE78_29A690, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 7, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int8_t>(reg(ctx, 7)))));
    call(rdram, ctx, runtime, 0x29AE78u);
    ctx->pc = reg(ctx, 31);
}
