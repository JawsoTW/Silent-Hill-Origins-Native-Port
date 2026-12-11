// 0x1A5328 AddToGlobalList_1A5328(item): AddOrUpdate_1A4938(GetGlobal_1A47B0(), item).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5328, AddToGlobalList_1A5328, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t item = reg64(ctx, 4);
    setReg64(ctx, 16, item);
    call(rdram, ctx, runtime, 0x1A47B0u, {}); // GetGlobal_1A47B0()
    setReg64(ctx, 5, item);
    setReg64(ctx, 4, reg64(ctx, 2));
    call(rdram, ctx, runtime, 0x1A4938u, {}); // AddOrUpdate_1A4938(list, item)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
