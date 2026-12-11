// 0x1AC118 NearestOnPath_1AC118(out, path, point): NearestOnPath_1AC208(out, path, point, path+0x1074, path+0x1070,
// a scratch area on the stack) and returns out.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AC118, NearestOnPath_1AC118, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[31], 8);
    const uint64_t out = reg64(ctx, 4);
    const uint32_t path = arg(ctx, 1);
    setReg(ctx, 7, path + 0x1074u);
    setReg(ctx, 8, path + 0x1070u);
    setReg64(ctx, 16, out);
    setReg(ctx, 9, frame.at(0u));
    call(rdram, ctx, runtime, 0x1AC208u, {}); // NearestOnPath_1AC208(out, path, point, path+0x1074, path+0x1070, sp)
    setReg64(ctx, 2, out);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x10u)), 8);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    retVoid(ctx);
}
