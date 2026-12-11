// 0x1A5268 DestroyItem69B248_1A5268(self, flags): destructor: vtables 0x69B248 (+0x34) and 0x69B228 (+0x3C), takes
// self out of the global list (RemoveItem_1A4998(GetGlobal_1A47B0(), self)), frees the arrays +0x44 / +0x48 / +0x4C
// that are there (OperatorDeleteArray), then the base destructor Destroy_13C210(self, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5268, DestroyItem69B248_1A5268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4), flags = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, selfReg);
    setReg(ctx, 3, 0x69B248u);
    setReg(ctx, 2, 0x69B228u);
    setReg64(ctx, 17, flags);
    g.st32(self + 0x34u, 0x69B248u);
    g.st32(self + 0x3Cu, 0x69B228u);
    call(rdram, ctx, runtime, 0x1A47B0u, {}); // GetGlobal_1A47B0()
    setReg64(ctx, 4, reg64(ctx, 2));
    setReg64(ctx, 5, selfReg);
    call(rdram, ctx, runtime, 0x1A4998u, {}); // RemoveItem_1A4998(list, self)
    for (uint32_t at = 0x44u; at <= 0x4Cu; at += 4u)
    {
        const uint32_t array = g.ld32(self + at);
        setReg(ctx, 4, array);
        if (array != 0)
            call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(array)
    }
    setReg64(ctx, 4, selfReg);
    setReg64(ctx, 5, flags);
    call(rdram, ctx, runtime, 0x13C210u, {}); // Destroy_13C210(self, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
