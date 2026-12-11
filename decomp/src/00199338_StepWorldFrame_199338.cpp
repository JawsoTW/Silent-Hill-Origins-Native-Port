// 0x199338 StepWorldFrame(owner, dt f12): takes the world of owner->+0xC's first word (GetField4_2AD8A0), sets its
// +0xF8 callback to 0x199190 and its time (SetFloat 0x2B2AF8), runs its three update passes (0x2AEEA8, 0x2AFCD0,
// 0x2AFA18) and Call2D2BB0IfActive, then steps it (UpdateWorldStep 0x2B2B68) with dt and a word picked by the index
// at 0x338BC8 from a 4 KB stack buffer that was just cleared (so 0 for any index below 0x400; the game reads past
// it otherwise), which is also stored back at 0x338BC8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x199338, StepWorldFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0);
    const Frame frame(ctx, 0x1030);
    const uint32_t sp = frame.at(0);
    std::memcpy(mem(rdram, frame.at(0x1010)), &ctx->r[16], 16);
    g.stf(frame.at(0x1020), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x1000)), &ctx->r[31], 8);
    const float dt = ctx->f[12];
    constexpr uint32_t kIndex = 0x338BC8u;
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg(ctx, 4, a0);
        call(rdram, ctx, runtime, fn, {});
    };

    callWith(0x2AD8A0u, g.ld32(g.ld32(owner + 0xCu))); // GetField4_2AD8A0
    const uint32_t world = static_cast<uint32_t>(reg64(ctx, 2));
    g.st32(world + 0xF8u, 0x199190u);
    ctx->f[12] = dt;
    callWith(0x2B2AF8u, world); // SetFloat
    callWith(0x2AEEA8u, world);
    callWith(0x2AFCD0u, world);
    callWith(0x2AFA18u, world);
    callWith(0x2B2B20u, world); // Call2D2BB0IfActive
    for (uint32_t at = sp + 0xFFCu;; at -= 4u) // the buffer, cleared from the top
    {
        g.st32(at, 0u);
        if (at == sp)
            break;
    }
    const uint32_t picked = g.ld32(sp + (g.ld32(kIndex) << 2));
    g.st32(kIndex, picked);
    setReg(ctx, 5, picked);
    setReg(ctx, 6, 0x340000u);
    ctx->f[12] = dt;
    callWith(0x2B2B68u, world); // UpdateWorldStep

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x1010)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x1000)), 8);
    ctx->f[20] = g.ldf(frame.at(0x1020));
    retVoid(ctx);
}
