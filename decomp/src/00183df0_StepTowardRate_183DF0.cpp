// 0x183DF0 StepTowardRate_183DF0(self, target): sets the target's +0x9C to 3 (SetField9CTo3), then steps the
// target's motion (+0xA0, its +0x20) toward the rate in self's settings (self+0 -> +0xC) with StepTowards.
// Returns self.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x183DF0, StepTowardRate_183DF0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    const uint64_t selfReg = reg64(ctx, 4), targetReg = reg64(ctx, 5);
    const uint32_t self = arg(ctx, 0), target = arg(ctx, 1);
    std::memcpy(mem(rdram, frame.at(0x20u)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10u)), &ctx->r[17], 16);
    setReg64(ctx, 16, targetReg);
    setReg64(ctx, 17, selfReg);
    std::memcpy(mem(rdram, frame.at(0u)), &ctx->r[31], 8);
    setReg64(ctx, 4, targetReg);
    call(rdram, ctx, runtime, 0x183EF0u, {}); // SetField9CTo3(target)
    const uint32_t settings = g.ld32(self);
    setReg(ctx, 3, settings);
    const uint32_t motion = g.ld32(target + 0xA0u);
    setReg(ctx, 2, motion);
    ctx->f[12] = g.ldf(settings + 0xCu);
    setReg(ctx, 4, g.ld32(motion + 0x20u));
    call(rdram, ctx, runtime, 0x276498u, {}); // StepTowards(motion+0x20, rate)
    setReg64(ctx, 2, selfReg);
    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20u)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10u)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0u)), 8);
    retVoid(ctx);
}
