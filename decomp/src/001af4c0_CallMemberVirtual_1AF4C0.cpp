// 0x1AF4C0 CallMemberVirtual_1AF4C0(obj, unused, value): calls the virtual function at slot +0x28 of the vtable at
// obj+0x258 (this = obj + the halfword at +0x28, the function at +0x2C) with value, and returns what it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AF4C0, CallMemberVirtual_1AF4C0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint32_t obj = arg(ctx, 0);
    setReg64(ctx, 5, reg64(ctx, 6));
    const uint32_t vtable = g.ld32(obj + 0x258u);
    setReg(ctx, 2, vtable);
    const int16_t adjust = static_cast<int16_t>(g.ld16(vtable + 0x28u));
    setReg(ctx, 3, static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    const uint32_t fn = g.ld32(vtable + 0x2Cu);
    setReg(ctx, 6, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn, {}); // virtual +0x28(value)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
