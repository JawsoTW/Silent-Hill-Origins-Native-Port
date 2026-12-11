// 0x19E500 DestroyResource_19E500(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69A928;
// when it has a pool (+0x38) takes its size (+0x24) off the pool's total (+0xC) and off the global total
// [0x5C0160]; destroys the resource +0x18 when there is one (Dtor_218780(resource, 3)) and runs the base
// destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19E500, DestroyResource_19E500, ps2x_decomp::Calls)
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
    setReg(ctx, 2, 0x69A928u);
    g.st32(obj + 0x3Cu, 0x69A928u);
    const uint32_t pool = g.ld32(obj + 0x38u);
    setReg(ctx, 3, pool);
    setReg64(ctx, 17, flagsReg);
    if (pool != 0)
    {
        const uint32_t size = g.ld32(obj + 0x24u);
        setReg(ctx, 4, size);
        setReg(ctx, 5, 0x5C0000u);
        setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
        g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
        setReg(ctx, 3, g.ld32(0x5C0160u) - size);
        g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    }
    const uint32_t resource = g.ld32(obj + 0x18u);
    setReg(ctx, 4, resource);
    if (resource != 0)
    {
        setReg(ctx, 5, 3u);
        call(rdram, ctx, runtime, 0x218780u, {}); // Dtor_218780(resource, 3)
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
