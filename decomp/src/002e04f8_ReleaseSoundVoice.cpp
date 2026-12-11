// 0x2E04F8 ReleaseSoundVoice (v): only for an active voice (flag 1 of +0xC; else 0): unlinks it (+0 next, +4 prev); its channel +8 (when set)
// is stopped (0x2D9DC0(ch, 6, 2, 0), then 0x2D9C40(ch, 6, 1, 0) when that was set, and 0x2D9CF0(ch, 9, 1, 0)) and cleared;
// the voice goes on the free list at gp-0x6FD8, the active count gp-0x73E8 drops by one and the used memory gp-0x73E4 by
// +0x10; flags lose bits 0-1, +0x20 = +0x24, +0x10 and +0x58 are cleared; returns the new flags
#include "decomp_d.h"

PS2X_DECOMP(0x2E04F8, ReleaseSoundVoice, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t v = arg(ctx, 0), list = 0x6BB070u - 0x6FD8u;
    if ((g.ld32(v + 0xC) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(g.ld32(v + 4), g.ld32(v));
    g.st32(g.ld32(v) + 4, g.ld32(v + 4));
    const uint32_t ch = g.ld32(v + 8);
    if (ch != 0)
    {
        jal(rdram, ctx, runtime, 0x2D9DC0u, {ch, 6u, 2u, 0u});
        if (reg64(ctx, 2) != 0)
            jal(rdram, ctx, runtime, 0x2D9C40u, {ch, 6u, 1u, 0u});
        jal(rdram, ctx, runtime, 0x2D9CF0u, {ch, 9u, 1u, 0u});
        g.st32(v + 8, 0);
    }
    const uint32_t first = g.ld32(list);
    g.st32(v + 4, list);
    g.st32(v, first);
    const uint32_t active = g.ld32(0x6BB070u - 0x73E8u);
    const uint32_t head = g.ld32(list);
    const uint32_t used = g.ld32(0x6BB070u - 0x73E4u);
    g.st32(head + 4, v);
    g.st32(list, v);
    g.st32(0x6BB070u - 0x73E8u, active - 1);
    const uint32_t size = g.ld32(v + 0x10), flags = g.ld32(v + 0xC), reset = g.ld32(v + 0x24);
    g.st32(0x6BB070u - 0x73E4u, used - size);
    g.st32(v + 0x20, reset);
    g.st32(v + 0xC, flags & 0xFFFFFFFCu);
    g.st32(v + 0x10, 0);
    g.st32(v + 0x58, 0);
    ret(ctx, flags & 0xFFFFFFFCu);
}
