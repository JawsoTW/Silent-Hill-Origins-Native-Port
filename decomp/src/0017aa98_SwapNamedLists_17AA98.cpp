// 0x17AA98 SwapNamedLists(owner, names): unless owner+0x24 is 0 and HasNonZero10_6B4120 says something is still
// busy (then it answers 0), the two holders at owner+0xC8 are compared with the two names at names+0xC: a holder
// whose name (its +4) differs from a given name, or that has no name to keep, is destroyed (DestroyHolder_203758,
// its buffer freed, its list (count +0xC, head +0x10, tail +0x14, vtable 0x696A48 at +0x18) unlinked node by node
// and freed, the holder freed) and its slot cleared. After 0x2012A0, every named slot that is empty is opened again
// (Call2052A8With1 0x206030 (name, 0)) and counted (IncCountChain20 0x204970). Answers 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17AA98, SwapNamedLists, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t owner = arg(ctx, 0), names = arg(ctx, 1);
    const Frame frame(ctx, 0x90);
    const auto saveArea = [&](int r) { return frame.at(r == 31 ? 0u : 0x80u - static_cast<uint32_t>(r - 16) * 0x10u); };
    for (int r = 16; r <= 23; ++r)
        std::memcpy(mem(rdram, saveArea(r)), &ctx->r[r], 16);
    std::memcpy(mem(rdram, saveArea(31)), &ctx->r[31], 8);
    const auto finish = [&](uint32_t v0) {
        for (int r = 16; r <= 23; ++r)
            std::memcpy(&ctx->r[r], mem(rdram, saveArea(r)), 16);
        std::memcpy(&ctx->r[31], mem(rdram, saveArea(31)), 8);
        ret(ctx, v0);
    };
    constexpr uint32_t kDelete = 0x2022E0u;
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg64(ctx, 4, sext(a0));
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };

    if (g.ld32(owner + 0x24u) == 0)
    {
        call(rdram, ctx, runtime, 0x1EF8E0u, {}); // HasNonZero10_6B4120
        if (static_cast<uint32_t>(reg64(ctx, 2)) != 0)
            return finish(0u);
    }

    const uint32_t slots = owner + 0xC8u, wanted = names + 0xCu;
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t slot = slots + i * 4u;
        const uint32_t current = g.ld32(slot);
        if (current == 0)
            continue;
        const uint32_t name = g.ld32(wanted + i * 4u);
        if (name != 0)
        {
            setReg64(ctx, 5, sext(name));
            if (callWith(0x31287Cu, g.ld32(current + 4u)) == 0) // strcmp: the same, keep it
                continue;
        }
        const uint32_t holder = g.ld32(slot);
        if (holder != 0)
        {
            callWith(0x203758u, holder); // DestroyHolder_203758
            const uint32_t list = holder + 0xCu;
            callWith(kDelete, g.ld32(holder + 4u));
            const uint32_t head = g.ld32(list + 4u);
            g.st32(list + 0xCu, 0x696A48u);
            if (head != 0)
            {
                uint32_t node = g.ld32(list + 4u);
                for (;;)
                {
                    if (node == 0) // the branch-likely: exits unless the head is back
                    {
                        if (g.ld32(list + 4u) == 0)
                            break;
                        node = g.ld32(list + 4u);
                        continue;
                    }
                    const uint32_t prev = g.ld32(node + 8u), next = g.ld32(node + 4u);
                    g.st32(prev != 0 ? prev + 4u : list + 4u, next);
                    const uint32_t next2 = g.ld32(node + 4u), prev2 = g.ld32(node + 8u);
                    g.st32(next2 != 0 ? next2 + 8u : list + 8u, prev2);
                    callWith(kDelete, node);
                    g.st32(list, g.ld32(list) - 1u);
                    if (g.ld32(list + 4u) == 0)
                        break;
                    node = g.ld32(list + 4u);
                }
            }
            callWith(kDelete, holder);
        }
        g.st32(slots + i * 4u, 0u);
    }

    call(rdram, ctx, runtime, 0x2012A0u, {});
    for (uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t name = g.ld32(wanted + i * 4u);
        if (name == 0 || g.ld32(slots + i * 4u) != 0)
            continue;
        setReg(ctx, 5, 0u);
        const uint32_t opened = callWith(0x206030u, name); // Call2052A8With1
        g.st32(slots + i * 4u, opened);
        callWith(0x204970u, opened); // IncCountChain20
    }
    finish(1u);
}
