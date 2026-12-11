// 0x19EC28 DestroyObject69A5B8_19EC28(obj, flags): destructor: sets the vtable +0x3C to 0x69A5B8, frees the array
// at +0x18 when there is one (OperatorDeleteArray) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19EC28, DestroyObject69A5B8_19EC28, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x6A0000u);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    setReg(ctx, 2, 0x69A5B8u);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    g.st32(obj + 0x3Cu, 0x69A5B8u);
    const uint32_t array = g.ld32(obj + 0x18u);
    setReg(ctx, 4, array);
    setReg64(ctx, 17, flagsReg);
    if (array != 0)
        call(rdram, ctx, runtime, 0x202350u, {}); // OperatorDeleteArray(array)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
