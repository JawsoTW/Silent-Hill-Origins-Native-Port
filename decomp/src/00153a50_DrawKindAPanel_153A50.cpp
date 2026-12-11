// 0x153A50 DrawKindAPanel(alpha f12): takes the kind-10 draw object (GetByKind_1B33F8), sets byte 1 of its +0x50
// word to 0x33, calls the hook at [0x730FE8] (1, its first word, the new +0x50 word), then builds a 32 x 20 quad at
// (408, 420) from the string table 0x3385E8 (0x1B38A8: f16 = [0x730FE0], f17 = alpha, f18 = 0, f19 = 1, the stack
// words 1 and -1) into a buffer on the stack and draws it (CallHook730FF8_4 0x1B3FE0, 4).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153A50, DrawKindAPanel, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const float alpha = ctx->f[12];
    const Frame frame(ctx, 0x140);
    const uint32_t sp = frame.at(0);
    g.stf(frame.at(0x130), ctx->f[20]);
    std::memcpy(mem(rdram, frame.at(0x120)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x110)), &ctx->r[31], 8);
    constexpr uint32_t kDraw = 0x730FD8u;

    setReg(ctx, 4, 0xAu);
    call(rdram, ctx, runtime, 0x1B33F8u, {}); // GetByKind_1B33F8
    const uint32_t object = static_cast<uint32_t>(reg64(ctx, 2));
    const uint32_t flags = (g.ld32(object + 0x50u) & 0xFFFF00FFu) | 0x3300u;
    const uint32_t first = g.ld32(object);
    g.st32(object + 0x50u, flags);
    setReg64(ctx, 6, sext(flags));
    setReg64(ctx, 5, sext(first));
    setReg(ctx, 4, 1u);
    call(rdram, ctx, runtime, g.ld32(kDraw + 0x10u), {});

    ctx->f[17] = alpha;
    ctx->f[16] = g.ldf(kDraw + 8u);
    ctx->f[12] = 408.0f;
    ctx->f[13] = 420.0f;
    ctx->f[14] = 32.0f;
    ctx->f[15] = 20.0f;
    ctx->f[18] = 0.0f;
    ctx->f[19] = 1.0f;
    g.stf(sp, 1.0f);
    g.stf(sp + 8u, -1.0f);
    setReg(ctx, 4, sp + 0x10u);
    setReg(ctx, 5, 0x3385E8u);
    setReg(ctx, 6, 0u);
    call(rdram, ctx, runtime, 0x1B38A8u, {});
    setReg(ctx, 4, sp + 0x10u);
    setReg(ctx, 5, 4u);
    call(rdram, ctx, runtime, 0x1B3FE0u, {}); // CallHook730FF8_4

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x120)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0x110)), 8);
    ctx->f[20] = g.ldf(frame.at(0x130));
    retVoid(ctx);
}
