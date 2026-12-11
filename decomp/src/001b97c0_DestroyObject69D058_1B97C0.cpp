// 0x1B97C0 DestroyObject69D058_1B97C0(self, flags): destructor: vtable (+0x258) 0x69D058, frees the buffer +0x260
// (and clears it) when there is one, then the base destructor Destroy_1AEEA0(self, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B97C0, DestroyObject69D058_1B97C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg(ctx, 2, 0x69D058u);
    setReg64(ctx, 16, selfReg);
    g.st32(self + 0x258u, 0x69D058u);
    const uint32_t buffer = g.ld32(self + 0x260u);
    setReg(ctx, 4, buffer);
    setReg64(ctx, 17, flags);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {}); // OperatorDelete(buffer)
        g.st32(self + 0x260u, 0u);
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x1AEEA0u, {}); // Destroy_1AEEA0(self, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
