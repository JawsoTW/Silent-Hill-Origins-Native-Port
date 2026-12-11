// 0x1DC240 UpdateAnimatedNode(node): updates a node with an animation +0x18. When the animation has a base
// (GetAtBase33E6D0 0x1DFA18) and one of its frames (+0x20 table, +0x24 count) has a byte +7 below 0xFF, the node is
// put at the head of the list [0x33E668] (link at node + [0x33E664] + 0x20) and returned. Otherwise the animation
// is applied (ApplyAnimation_1DB638; when it answers non-zero Call256620Then256670 on +0x18), the render state 0x14
// is read into the stack and set to [0x33E640] (the hooks [0x730FEC] / [0x730FE8]), and the slot hook runs
// (RunSlotHook33E670 0x1DCF60), whose answer it returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DC240, UpdateAnimatedNode, ps2x_decomp::Calls)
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

    // a frame still showing (byte +7 below 0xFF) in an animation with a base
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
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, sp);
    callAt(g.ld32(0x730FECu));
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 5, g.ld32(0x33E640u));
    callAt(g.ld32(0x730FE8u));
    setReg(ctx, 4, node);
    return finish(callAt(0x1DCF60u)); // RunSlotHook33E670
}
