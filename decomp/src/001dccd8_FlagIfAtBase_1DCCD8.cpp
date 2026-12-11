// 0x1DCCD8 FlagIfAtBase_1DCCD8(obj, out): asks GetAtBase33E6D4(obj, out); when it answers non-zero, *out = 1.
// Returns obj.
// (Its funcs2 start 0x1DCCC8 is the previous function's last words.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCCD8, FlagIfAtBase_1DCCD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t obj = reg64(ctx, 4), out = reg64(ctx, 5);
    setReg64(ctx, 16, obj);
    setReg64(ctx, 17, out);
    call(rdram, ctx, runtime, 0x1E0438u, {}); // GetAtBase33E6D4(obj, out)
    const uint64_t found = reg64(ctx, 2);
    setReg(ctx, 2, 1u);
    if (found != 0)
        g.st32(static_cast<uint32_t>(out), 1u);
    setReg64(ctx, 2, obj);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    retVoid(ctx);
}
