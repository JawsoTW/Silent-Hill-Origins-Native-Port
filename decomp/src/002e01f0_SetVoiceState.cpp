// 0x2E01F0 SetVoiceState (voice, state): 0 starts it (0x2DFD58), 2 stops it when active (flag 1 of +0xC, 0x2DFEF0), 1 releases an
// active voice: off its list (+0 next, +4 prev), its owner (+8) told (0x2D9DC0(owner, 6, 2, 0), then 0x2D9C40(owner, 6, 1,
// 0) when that gives non-zero, and 0x2D9CF0(owner, 9, 1, 0)) and dropped, back on the free list at gp-0x6FD8 (one fewer
// in use at gp-0x73E8, its size +0x10 taken off gp-0x73E4), +0x20 = +0x24, flags 1 and 2 cleared, +0x10 and +0x58 cleared
#include "decomp_d.h"

PS2X_DECOMP(0x2E01F0, SetVoiceState, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t v64 = reg64(ctx, 4), state = reg64(ctx, 5);
    const uint32_t v = static_cast<uint32_t>(v64), gp = 0x6BB070u;
    if (state == 0)
    {
        setReg(ctx, 2, 2);
        setReg64(ctx, 4, v64);
        jal(rdram, ctx, runtime, 0x2DFD58u);
        retVoid(ctx);
        return;
    }
    if (state == 2)
    {
        const uint32_t active = g.ld32(v + 0xC) & 1;
        setReg(ctx, 2, active);
        if (active != 0)
        {
            setReg64(ctx, 4, v64);
            jal(rdram, ctx, runtime, 0x2DFEF0u);
        }
        retVoid(ctx);
        return;
    }
    if (state != 1)
    {
        ret(ctx, 2);
        return;
    }
    if ((g.ld32(v + 0xC) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(v + 4), g.ld32(v));
    g.st32(g.ld32(v) + 4, g.ld32(v + 4));
    const uint32_t owner = g.ld32(v + 8);
    setReg(ctx, 4, owner);
    if (owner != 0)
    {
        jal(rdram, ctx, runtime, 0x2D9DC0u, {owner, 6, 2, 0});
        if (reg64(ctx, 2) != 0)
            jal(rdram, ctx, runtime, 0x2D9C40u, {owner, 6, 1, 0});
        jal(rdram, ctx, runtime, 0x2D9CF0u, {owner, 9, 1, 0});
    }
    g.st32(v + 8, 0);
    const uint32_t head = gp - 0x6FD8u;
    const uint32_t first = g.ld32(head);
    g.st32(v + 4, head);
    g.st32(v, first);
    const uint32_t used = g.ld32(gp - 0x73E8u);
    const uint32_t now = g.ld32(head);
    const uint32_t bytes = g.ld32(gp - 0x73E4u);
    g.st32(now + 4, v);
    g.st32(head, v);
    g.st32(gp - 0x73E8u, used - 1);
    const uint32_t size = g.ld32(v + 0x10), flags = g.ld32(v + 0xC), reset = g.ld32(v + 0x24);
    g.st32(gp - 0x73E4u, bytes - size);
    g.st32(v + 0x20, reset);
    g.st32(v + 0xC, flags & 0xFFFFFFFCu);
    g.st32(v + 0x10, 0);
    g.st32(v + 0x58, 0);
    ret(ctx, flags & 0xFFFFFFFCu);
}
