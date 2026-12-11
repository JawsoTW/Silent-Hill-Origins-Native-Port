// 0x29A940 OstreamPrintShort(...): C++ library, ostream operator<<(short) through OstreamPrintInt: sign-extends the low 16 bits of argument register 5, then calls 0x298E18 with the arguments and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29A940, OstreamPrintShort, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(reg(ctx, 5)))));
    call(rdram, ctx, runtime, 0x298E18u);
    ctx->pc = reg(ctx, 31);
}
