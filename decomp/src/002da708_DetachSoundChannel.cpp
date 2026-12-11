// 0x2DA708 DetachSoundChannel (ch, a, b): its class (+0) +0x34 hook (when set); takes it off its parent list (+0x14 next, +0x18 prev, then
// cleared), empties its child ring at +0xC (just unlinking), with flag 1 of +0x1C runs ForEachChannel (0x2DAAC8) for kinds 1
// and 2; unlinks it from its own list (+4 next, +8 prev) and finishes with 0x2E4258(ch, a, b, prev)
#include "decomp_d.h"

PS2X_DECOMP(0x2DA708, DetachSoundChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t ch64 = reg64(ctx, 4), a = reg64(ctx, 5), b = reg64(ctx, 6);
    const uint32_t ch = static_cast<uint32_t>(ch64), head = ch + 0xC;
    const uint32_t hook = g.ld32(g.ld32(ch) + 0x34);
    if (hook != 0)
        jal(rdram, ctx, runtime, hook);
    if (g.ld32(ch + 0x14) != 0)
    {
        g.st32(g.ld32(ch + 0x18), g.ld32(ch + 0x14));
        g.st32(g.ld32(ch + 0x14) + 4, g.ld32(ch + 0x18));
        g.st32(ch + 0x18, 0);
        g.st32(ch + 0x14, 0);
    }
    for (uint32_t node = g.ld32(head); node != head;)
    {
        const uint32_t prev = g.ld32(node + 4), next = g.ld32(node);
        g.st32(prev, next);
        const uint32_t p2 = g.ld32(node + 4), n2 = g.ld32(node);
        g.st32(n2 + 4, p2);
        node = next;
    }
    if ((g.ld32(ch + 0x1C) & 1) != 0)
    {
        setReg64(ctx, 4, ch64);
        setReg(ctx, 5, 1);
        setReg(ctx, 6, head);
        jal(rdram, ctx, runtime, 0x2DAAC8u);
        setReg64(ctx, 4, ch64);
        setReg(ctx, 5, 2);
        jal(rdram, ctx, runtime, 0x2DAAC8u);
    }
    const uint32_t prev = g.ld32(ch + 8);
    g.st32(prev, g.ld32(ch + 4));
    g.st32(g.ld32(ch + 4) + 4, g.ld32(ch + 8));
    setReg64(ctx, 4, ch64);
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg(ctx, 7, prev);
    jal(rdram, ctx, runtime, 0x2E4258u);
    retVoid(ctx);
}
