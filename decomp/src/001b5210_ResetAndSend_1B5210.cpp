// 0x1B5210 ResetAndSend_1B5210(self): ResetDial_1B8658(self), +0x37C = SendTo_1B25F0(+0x44, +0x378), then
// Advance_1B5270(self).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B5210, ResetAndSend_1B5210, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0);
    setReg64(ctx, 16, selfReg);
    call(rdram, ctx, runtime, 0x1B8658u, {}); // ResetDial_1B8658(self)
    setReg(ctx, 5, g.ld32(self + 0x378u));
    setReg(ctx, 4, g.ld32(self + 0x44u));
    call(rdram, ctx, runtime, 0x1B25F0u, {}); // SendTo_1B25F0(+0x44, +0x378)
    g.st32(self + 0x37Cu, static_cast<uint32_t>(reg64(ctx, 2)));
    setReg64(ctx, 4, selfReg);
    call(rdram, ctx, runtime, 0x1B5270u, {}); // Advance_1B5270(self)
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
