// 0x2F9480 AdvanceStreamFrame (h, frame, last): for the stream s = h->+0x40: before the last frame (or last = -1) starts it if idle (h+8 = 0,
// s+8 = 1), runs 0x2F91C8(s, 0) and, when that gives something, 0x2F9B60(s) (the result: whether it did); else runs
// 0x2F91C8(s, 0) (the result) and the owner's callback s+0x18 (with its gp s+0x20) as (h, &one, s+0x1C); then, unless
// s+0x878 is set (then 0), 0x2FA758(s, s+0x128, s+4), toggles s+0x130 (not in state 3 or after the callback),
// h+8 = s+0x128 - s+0xC0, and while s+0x130 is clear moves s+0x128 and s+4 on by one
#include "decomp_d.h"

PS2X_DECOMP(0x2F9480, AdvanceStreamFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x70);
    const uint32_t sp = reg(ctx, 29), h = arg(ctx, 0);
    const uint64_t h64 = reg64(ctx, 4), last = reg64(ctx, 6);
    const uint32_t s = g.ld32(h + 0x40);
    bool calledBack = false;
    uint64_t result;
    if (last == ~0ull || static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(last))
    {
        if (g.ld32(s + 8) == 0)
        {
            g.st32(h + 8, 0);
            g.st32(s + 8, 1);
        }
        jal(rdram, ctx, runtime, 0x2F91C8u, {s, 0});
        result = 0;
        if (reg64(ctx, 2) != 0)
        {
            jal(rdram, ctx, runtime, 0x2F9B60u, {s});
            result = reg64(ctx, 2) != 0;
        }
    }
    else
    {
        jal(rdram, ctx, runtime, 0x2F91C8u, {s, 0});
        result = reg64(ctx, 2);
        g.st32(sp, 1);
        calledBack = true; // (s0 = 1 from here on in the game, callback or not)
        const uint32_t owner = h64 != 0 ? g.ld32(h + 0x40) : 0;
        if (owner != 0 && g.ld32(owner + 0x18) != 0)
        {
            const uint32_t fn = g.ld32(owner + 0x18);
            const uint64_t gp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(owner + 0x20));
            setReg(ctx, 7, fn);  // a3 and t0 as the game leaves them
            setReg(ctx, 8, 12);
            jal(rdram, ctx, runtime, fn, {h, sp, g.ld32(owner + 0x1C)});
            setReg64(ctx, 28, gp);
        }
    }
    if (g.ld32(s + 0x878) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2FA758u, {s, g.ld32(s + 0x128), g.ld32(s + 4)});
    if (g.ld32(s + 0x184) != 3 && !calledBack)
        g.st32(s + 0x130, g.ld32(s + 0x130) == 0);
    g.st32(h + 8, g.ld32(s + 0x128) - g.ld32(s + 0xC0));
    if (g.ld32(s + 0x130) == 0)
    {
        const uint32_t next = g.ld32(s + 0x128) + 1, count = g.ld32(s + 4) + 1;
        g.st32(s + 0x128, next);
        g.st32(s + 4, count);
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
