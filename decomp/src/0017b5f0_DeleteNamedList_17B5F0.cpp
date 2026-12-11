// 0x17B5F0 DeleteNamedList(-, entry): finds the holder named by entry+0xC (FindByName_702CE0 0x204530). If there
// is one, it is destroyed (DestroyHolder_203758), its buffer (+4) freed, the list at +0xC (count, head +0x10, tail
// +0x14) gets the vtable 0x696A48 at +0x18 and every node (next +4, prev +8) is unlinked and freed, then the holder
// itself is freed. Either way 0x2012A0 runs after. Answers 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17B5F0, DeleteNamedList, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0)), &ctx->r[31], 8);
    constexpr uint32_t kDelete = 0x2022E0u;
    const auto callWith = [&](uint32_t fn, uint32_t a0) {
        setReg(ctx, 4, a0);
        call(rdram, ctx, runtime, fn, {});
    };

    callWith(0x204530u, g.ld32(entry + 0xCu)); // FindByName_702CE0
    const uint32_t holder = static_cast<uint32_t>(reg64(ctx, 2));
    setReg64(ctx, 4, reg64(ctx, 2));
    if (holder != 0)
    {
        call(rdram, ctx, runtime, 0x203758u, {}); // DestroyHolder_203758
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
    call(rdram, ctx, runtime, 0x2012A0u, {});

    std::memcpy(&ctx->r[16], mem(rdram, frame.at(0x20)), 16);
    std::memcpy(&ctx->r[17], mem(rdram, frame.at(0x10)), 16);
    std::memcpy(&ctx->r[31], mem(rdram, frame.at(0)), 8);
    ret(ctx, 1u);
}
