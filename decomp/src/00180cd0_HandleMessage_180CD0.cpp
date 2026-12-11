// 0x180CD0 HandleMessage_180CD0(self, msg): message handler: for the message [0x6F88A8] it calls DoNothing_180D48;
// for the message [0x6F8910], when self is running (+8) and 0x182568(self+0x20) says so, it stops (Stop_180A38).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180CD0, HandleMessage_180CD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    setReg(ctx, 2, 0x700000u);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 3, g.ld32(0x6F88A8u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    setReg64(ctx, 16, selfReg);
    if (id == g.ld32(0x6F88A8u))
    {
        call(rdram, ctx, runtime, 0x180D48u, {}); // DoNothing_180D48(self, id)
        return finish();
    }
    setReg(ctx, 2, 0x700000u);
    setReg(ctx, 3, g.ld32(0x6F8910u));
    if (id != g.ld32(0x6F8910u))
        return finish();
    setReg(ctx, 2, g.ld32(self + 8u));
    if (g.ld32(self + 8u) == 0)
        return finish();
    setReg(ctx, 4, g.ld32(self + 0x20u));
    call(rdram, ctx, runtime, 0x182568u, {}); // 0x182568(self+0x20)
    if (reg64(ctx, 2) == 0)
        return finish();
    setReg64(ctx, 4, selfReg);
    call(rdram, ctx, runtime, 0x180A38u, {}); // Stop_180A38(self)
    finish();
}
