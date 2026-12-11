// 0x150270 CallSwapped_150270(a, b): Call24BCD0Ex_14F080(b, a), its two arguments the other way round; returns its
// result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x150270, CallSwapped_150270, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    setReg64(ctx, 2, a);
    const Frame frame(ctx, 0x10);
    setReg64(ctx, 4, b);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 5, a);
    call(rdram, ctx, runtime, 0x14F080u, {}); // Call24BCD0Ex_14F080(b, a)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
