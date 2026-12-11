// 0x154428 HandleTimerMessage_154428(self, msg): message handler of the timer display: message [0x6BF050] turns it
// off (+0x48 = 0), [0x6BF020] turns it on (+0x48 = 1). Messages [0x6F8880] and [0x6F8918] with data (msg+4):
// [0x6F8880] sets +0x44 to GetFloat6BF9A0(0x10); [0x6F8918] draws the time (DrawTime_153FB0(self, data+0xC)) when
// it is on.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x154428, HandleTimerMessage_154428, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 3, 0x6C0000u);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    const auto finish = [&]() {
        std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
        retVoid(ctx);
    };
    setReg(ctx, 2, g.ld32(0x6BF050u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, id);
    setReg64(ctx, 16, selfReg);
    if (id == g.ld32(0x6BF050u))
    {
        g.st32(self + 0x48u, 0u);
        return finish();
    }
    setReg(ctx, 2, 0x6C0000u);
    setReg(ctx, 3, g.ld32(0x6BF020u));
    setReg(ctx, 2, 0x700000u);
    if (id == g.ld32(0x6BF020u))
    {
        setReg(ctx, 2, 1u);
        g.st32(self + 0x48u, 1u);
        return finish();
    }
    const uint32_t setId = g.ld32(0x6F8880u);
    setReg(ctx, 4, setId);
    setReg(ctx, 2, 0x700000u);
    if (id != setId)
    {
        setReg(ctx, 3, g.ld32(0x6F8918u));
        if (id != g.ld32(0x6F8918u))
            return finish();
    }
    const uint32_t data = g.ld32(msg + 4u);
    setReg(ctx, 5, data);
    if (data == 0)
        return finish();
    if (id != setId)
    {
        setReg(ctx, 2, g.ld32(self + 0x48u));
        if (g.ld32(self + 0x48u) == 0)
            return finish();
        setReg(ctx, 5, g.ld32(data + 0xCu));
        setReg64(ctx, 4, selfReg);
        call(rdram, ctx, runtime, 0x153FB0u, {}); // DrawTime_153FB0(self, data+0xC)
        return finish();
    }
    setReg(ctx, 4, 0x10u);
    call(rdram, ctx, runtime, 0x17E428u, {}); // GetFloat6BF9A0(0x10)
    g.stf(self + 0x44u, ctx->f[0]);
    finish();
}
