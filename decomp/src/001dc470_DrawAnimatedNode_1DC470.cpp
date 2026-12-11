// 0x1DC470 DrawAnimatedNode(node): applies a node's animation (ApplyAnimation_1DB638, then Call256620Then256670 on
// +0x18 when it answers non-zero) and draws it. The render state 0x14 is read into the stack and set to 1 when the
// node's slot (node + [0x33E664]) has +0xC, else to [0x33E640]; the slot's kind (+0x10, 0 when 7 or more) picks the
// draw function from the table 0x33E648 (called with node, slot, the table); then state 0x14 is put back and states
// 0xA = 5 and 0xB = 6 set (the hooks [0x730FEC] / [0x730FE8]). Returns node.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC470, DrawAnimatedNode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t sp = frame.at(0);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {19, 0x20}, {31, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const auto finish = [&](uint32_t v0) {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        ret(ctx, v0);
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    const auto renderState = [&](uint32_t hook, uint32_t a0, uint32_t a1) {
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        callAt(g.ld32(hook));
    };

    if (callAt(0x1DB638u) != 0) // ApplyAnimation_1DB638 (node)
    {
        setReg(ctx, 4, g.ld32(node + 0x18u));
        callAt(0x1DFA30u); // Call256620Then256670
    }
    renderState(0x730FECu, 0x14u, sp);
    const bool lit = g.ld32(node + g.ld32(0x33E664u) + 0xCu) != 0;
    renderState(0x730FE8u, 0x14u, lit ? 1u : g.ld32(0x33E640u));
    const uint32_t slot = node + g.ld32(0x33E664u);
    uint32_t kind = g.ld16(slot + 0x10u);
    if (kind >= 7u)
        kind = 0;
    setReg(ctx, 4, node);
    setReg(ctx, 5, slot);
    setReg(ctx, 6, 0x33E648u);
    callAt(g.ld32(0x33E648u + 4u * kind));
    renderState(0x730FE8u, 0x14u, g.ld32(sp));
    renderState(0x730FE8u, 0xAu, 5u);
    renderState(0x730FE8u, 0xBu, 6u);
    return finish(node);
}
