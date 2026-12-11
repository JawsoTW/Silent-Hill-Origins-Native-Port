// 0x1A9E38 ListUnlink_1A54A0(list, node): unlinks node from the list {+8 owner, +0xC head, +0x10 tail, +0x14 count;
// node +4 prev, +8 next}: count -= 1, and at 0 head = tail = 0 and nothing else; otherwise prev / next are joined
// (head moves to prev when node is the head, tail to next when it is the tail) and 0x1A54A0(list+8 owner, node,
// list) gets the node. Nodes are compared with the whole register as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9E38, ListUnlink_1A54A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kOwner = 0x8, kHead = 0xC, kTail = 0x10, kCount = 0x14, kPrev = 0x4, kNext = 0x8;
    const uint64_t list64 = reg64(ctx, 4), node = reg64(ctx, 5);
    const uint32_t list = static_cast<uint32_t>(list64), n = static_cast<uint32_t>(node);
    const uint32_t count = g.ld32(list + kCount) - 1u;
    g.st32(list + kCount, count);
    if (count == 0)
    {
        g.st32(list + kHead, 0);
        g.st32(list + kTail, 0);
        return ret(ctx, 0);
    }
    if (node != sext(g.ld32(list + kTail)))
        g.st32(g.ld32(n + kPrev) + kNext, g.ld32(n + kNext));
    if (node == sext(g.ld32(list + kHead)))
        g.st32(list + kHead, g.ld32(n + kPrev));
    else
    {
        g.st32(g.ld32(n + kNext) + kPrev, g.ld32(n + kPrev));
        if (node == sext(g.ld32(list + kHead)))
            g.st32(list + kHead, g.ld32(n + kPrev));
    }
    if (node == sext(g.ld32(list + kTail)))
        g.st32(list + kTail, g.ld32(n + kNext));
    setReg64(ctx, 6, list64);
    setReg(ctx, 4, g.ld32(list + kOwner));
    call(rdram, ctx, runtime, 0x1A54A0u);
    retVoid(ctx);
}
