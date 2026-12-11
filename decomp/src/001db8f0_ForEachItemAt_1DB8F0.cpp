// 0x1DB8F0 ForEachItemAt_1DB8F0(obj, value): when value (a float pointer) is set, runs ForEachItem276498_34(obj,
// value) with f12 = *value; returns obj. The game loads f12 in the branch's delay slot, so it reads *value even
// when value is 0.
// (Its funcs2 start 0x1DB8D0 is the previous functions' last stack fixups.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DB8F0, ForEachItemAt_1DB8F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x0u)), &ctx->r[31], 8);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t value = arg(ctx, 1);
    setReg64(ctx, 16, obj);
    ctx->f[12] = g.ldf(value);
    if (value != 0)
        call(rdram, ctx, runtime, 0x1DB948u, {}); // ForEachItem276498_34(obj, value)
    setReg64(ctx, 2, obj);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x0u)), 8);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    retVoid(ctx);
}
