// 0x18B268 HandleTreeMessage_18B268(self, msg): message handler: message [0x6F86D0] resets it (Clear_18A8A8, the
// 0x20 bytes at +8 zeroed, the matrix at +0x50 set to the identity with the position zero, +0x5C |= 0x20003);
// message [0x6F86C8] saves it (SaveTree_18A4E8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18B268, HandleTreeMessage_18B268, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x20);
    const uint64_t selfReg = reg64(ctx, 4);
    const uint32_t self = arg(ctx, 0), msg = arg(ctx, 1);
    setReg(ctx, 2, 0x700000u);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg(ctx, 3, g.ld32(0x6F86D0u));
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 5, id);
    setReg64(ctx, 16, selfReg);
    if (id == g.ld32(0x6F86D0u))
    {
        call(rdram, ctx, runtime, 0x18A8A8u, {}); // Clear_18A8A8(self, id)
        setReg(ctx, 4, self + 8u);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, 0x20u);
        call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(self+8, 0, 0x20)
        const uint32_t m = self + 0x50u;
        setReg(ctx, 3, m);
        setReg(ctx, 1, 0x3F800000u);
        ctx->f[1] = 1.0f;
        setReg(ctx, 4, 0x20003u);
        ctx->f[0] = 0.0f;
        g.stf(m + 0x28u, 1.0f);
        g.stf(m + 0x14u, 1.0f);
        g.stf(self + 0x50u, 1.0f);
        g.stf(m + 0x10u, 0.0f);
        g.stf(m + 0x8u, 0.0f);
        g.stf(self + 0x54u, 0.0f);
        g.stf(m + 0x24u, 0.0f);
        g.stf(m + 0x20u, 0.0f);
        g.stf(self + 0x68u, 0.0f);
        g.stf(m + 0x34u, 0.0f);
        g.stf(m + 0x38u, 0.0f);
        g.stf(self + 0x80u, 0.0f);
        setReg(ctx, 2, g.ld32(self + 0x5Cu) | 0x20003u);
        g.st32(self + 0x5Cu, g.ld32(self + 0x5Cu) | 0x20003u);
    }
    else
    {
        setReg(ctx, 2, 0x700000u);
        setReg(ctx, 3, g.ld32(0x6F86C8u));
        if (id == g.ld32(0x6F86C8u))
        {
            setReg64(ctx, 4, selfReg);
            call(rdram, ctx, runtime, 0x18A4E8u, {}); // SaveTree_18A4E8(self)
        }
    }
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
