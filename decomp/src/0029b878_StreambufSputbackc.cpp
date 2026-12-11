// 0x29B878 StreambufSputbackc(sb, c) (C++ library, std::streambuf::sputbackc(char)): 0x29D130 with c as a signed
// char. Returns what that returns (the character, or EOF).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B878, StreambufSputbackc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const int8_t c = static_cast<int8_t>(arg(ctx, 1));
    setReg(ctx, 5, static_cast<uint32_t>(static_cast<int32_t>(c)));
    call(rdram, ctx, runtime, 0x29D130u);
    ctx->pc = reg(ctx, 31);
}
