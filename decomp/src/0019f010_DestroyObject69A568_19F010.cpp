// 0x19F010 DestroyObject69A568_19F010(obj): destructor: sets the vtable +0x3C back to 0x69A568 (the base class)
// and runs the base destructor Dtor_6A3A00 (0x201658) on obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F010, DestroyObject69A568_19F010, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x10);
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x6A0000u);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg(ctx, 2, 0x69A568u);
    g.st32(obj + 0x3Cu, 0x69A568u);
    call(rdram, ctx, runtime, 0x201658u, {}); // Dtor_6A3A00(obj)
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
