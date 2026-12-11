// 0x158D90 DrawQuadBatches(a, b): draws every quad batch in the list at [0x338620] (next at +0, DrawQuadBatch
// 0x158BB0 (batch, a, b)) with alpha blending set up: the render states 8 / 12 / 15 are read first (the getter at
// [0x730FEC]) and put back after, 8 = 0, 12 = 1, 20 = 1, 9 = 2, 10 = 5, 11 = 2, 15 = 0 and SetRenderState2312A8
// (2, 0x800000A1) before; 11 = 6, 20 = 2, 8 = 1, 30 = 0 and SetRenderState2312A8 (2, 0x44) after. Nothing happens
// with an empty list.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x158D90, DrawQuadBatches, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5);
    const Frame frame(ctx, 0x70);
    const uint32_t sp = frame.at(0);
    const int saves[6][2] = {{20, 0x20}, {18, 0x40}, {19, 0x30}, {16, 0x60}, {17, 0x50}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        retVoid(ctx);
    };
    constexpr uint32_t kList = 0x338620u, kHooks = 0x730FD8u;
    const auto call2 = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
    };
    const auto set = [&](uint32_t which, uint64_t value) { call2(g.ld32(kHooks + 0x10u), which, value); };
    const auto get = [&](uint32_t which, uint32_t into) { call2(g.ld32(kHooks + 0x14u), which, into); };

    if (g.ld32(kList) == 0)
    {
        setReg(ctx, 2, 0u);
        return finish();
    }
    get(8u, sp);
    get(12u, sp + 4u);
    get(15u, sp + 8u);
    set(8u, 0u);
    set(12u, 1u);
    set(20u, 1u);
    set(9u, 2u);
    set(10u, 5u);
    set(11u, 2u);
    call2(0x2312A8u, 2u, sext(0x800000A1u)); // SetRenderState2312A8
    set(15u, 0u);
    for (uint32_t batch = g.ld32(kList); batch != 0; batch = g.ld32(batch))
    {
        setReg64(ctx, 6, b);
        call2(0x158BB0u, sext(batch), a); // DrawQuadBatch
    }
    set(11u, 6u);
    set(20u, 2u);
    set(8u, 1u);
    set(8u, g.ld32(sp) != 0 ? 1u : 0u);
    set(12u, g.ld32(sp + 4u) != 0 ? 1u : 0u);
    set(30u, 0u);
    set(15u, sext(g.ld32(sp + 8u)));
    call2(0x2312A8u, 2u, 0x44u);
    finish();
}
