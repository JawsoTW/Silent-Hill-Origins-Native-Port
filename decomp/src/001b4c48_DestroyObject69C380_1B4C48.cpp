// 0x1B4C48 DestroyObject69C380_1B4C48(self, flags): destructor: vtable (+0x3C) 0x69C380, Release_1B4C98(self,
// flags), then frees self when flags bit 0 is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4C48, DestroyObject69C380_1B4C48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69C380u);
    setReg64(ctx, 17, selfReg);
    setReg64(ctx, 16, flags);
    g.st32(self + 0x3Cu, 0x69C380u);
    call(rdram, ctx, runtime, 0x1B4C98u, {}); // Release_1B4C98(self, flags)
    if (flags & 1u)
    {
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(self)
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
