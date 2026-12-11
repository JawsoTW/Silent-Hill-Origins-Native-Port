// 0x1DC350 UpdateAnimatedNodeB(node): like UpdateAnimatedNode_1DC240. A node whose animation +0x18 has a base
// (GetAtBase33E6D0 0x1DFA18) and a frame with byte +7 below 0xFF is put at the head of the list [0x33E668] (link at
// node + [0x33E664] + 0x20) and returned. Otherwise the animation is applied (ApplyAnimation_1DB638, then
// Call256620Then256670 on +0x18 when it answers non-zero), the render state 0x14 is read into the stack, set to 1
// around the slot hook (RunSlotHook33E670 0x1DCF60) and put back (the hooks [0x730FEC] / [0x730FE8]). Returns the
// slot hook's answer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC350, UpdateAnimatedNodeB, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t node = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const uint32_t sp = frame.at(0);
    const int saves[3][2] = {{17, 0x20}, {16, 0x30}, {31, 0x10}};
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

    bool showing = false;
    const uint32_t anim = g.ld32(node + 0x18u);
    setReg(ctx, 4, anim);
    if (anim != 0 && callAt(0x1DFA18u) != 0) // GetAtBase33E6D0
    {
        const uint32_t again = g.ld32(node + 0x18u);
        if (again != 0)
        {
            const int32_t n = static_cast<int32_t>(g.ld32(again + 0x24u));
            uint32_t k = 0;
            setReg(ctx, 6, static_cast<uint32_t>(n));
            if (n > 0)
                for (uint32_t p = g.ld32(again + 0x20u);; p += 4u)
                {
                    const bool below = g.ld8(g.ld32(p) + 7u) < 0xFFu;
                    ++k;
                    if (below)
                    {
                        showing = true;
                        break;
                    }
                    if (static_cast<int32_t>(k) >= n)
                        break;
                }
            setReg(ctx, 5, k);
        }
    }
    if (showing)
    {
        g.st32(node + g.ld32(0x33E664u) + 0x20u, g.ld32(0x33E668u));
        g.st32(0x33E668u, node);
        return finish(node);
    }
    setReg(ctx, 4, node);
    if (callAt(0x1DB638u) != 0) // ApplyAnimation_1DB638
    {
        setReg(ctx, 4, g.ld32(node + 0x18u));
        callAt(0x1DFA30u); // Call256620Then256670
    }
    renderState(0x730FECu, 0x14u, sp);
    renderState(0x730FE8u, 0x14u, 1u);
    setReg(ctx, 4, node);
    const uint32_t result = callAt(0x1DCF60u); // RunSlotHook33E670
    renderState(0x730FE8u, 0x14u, g.ld32(sp));
    return finish(result);
}
