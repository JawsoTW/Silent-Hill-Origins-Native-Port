// 0x19E098 DestroyResource_19E098(obj, flags): destructor of a resource holder: sets the vtable +0x3C to 0x69AAB8,
// takes its size (+0x24) off its pool's total ([+0x38]+0xC) and off the global total [0x5C0160], destroys the
// resource +0x18 when there is one (its virtual destructor: vtable +0x298, this-offset +8, method +0xC, flags 3)
// and runs the base destructor Dtor_6A3A00(obj, flags).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19E098, DestroyResource_19E098, ps2x_decomp::Calls)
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
    g.st32(obj + 0x3Cu, 0x69AAB8u);
    const uint32_t pool = g.ld32(obj + 0x38u), size = g.ld32(obj + 0x24u);
    setReg(ctx, 4, size);
    setReg(ctx, 2, g.ld32(pool + 0xCu) - size);
    g.st32(pool + 0xCu, g.ld32(pool + 0xCu) - size);
    setReg(ctx, 3, g.ld32(0x5C0160u) - size);
    g.st32(0x5C0160u, g.ld32(0x5C0160u) - size);
    const uint32_t resource = g.ld32(obj + 0x18u);
    setReg(ctx, 6, resource);
    setReg64(ctx, 17, flagsReg);
    if (resource != 0)
    {
        const uint32_t vt = g.ld32(resource + 0x298u);
        setReg(ctx, 2, vt);
        setReg(ctx, 5, 3u);
        const uint32_t fn = g.ld32(vt + 0xCu);
        setReg(ctx, 3, fn);
        setReg(ctx, 4, resource + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vt + 8u))));
        call(rdram, ctx, runtime, fn, {}); // resource->~(3)
    }
    setReg64(ctx, 4, objReg);
    setReg64(ctx, 5, flagsReg);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj, flags)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
