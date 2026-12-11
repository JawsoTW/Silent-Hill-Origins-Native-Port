// 0x19EB50 DestroyResource_19EB50(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A608, takes its size
// (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], lets go of the resource +0x18
// (DeleteArrayAndObject_195780) and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19EB50, DestroyResource_19EB50, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t objReg = reg64(ctx, 4), flagsReg = reg64(ctx, 5);
    const uint32_t obj = arg(ctx, 0);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, objReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 7, 0x5C0000u);
    g.st32(obj + 0x3Cu, 0x69A608u);
    setReg64(ctx, 17, flagsReg);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 6, pool);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    setReg(ctx, 4, g.ld32(obj + 0x18u));
    call(rdram, ctx, runtime, 0x195780u, {}); // DeleteArrayAndObject_195780(resource)
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
