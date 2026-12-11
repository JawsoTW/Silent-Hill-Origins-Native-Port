// 0x2F95F0 DecodeStreamFrame (h, frame, last): for the stream s = h->+0x40 (s+0x130 cleared first): before the last frame (or last = -1) starts
// it if idle and runs 0x2F91C8(s, 0) then, when that gives something, 0x2F9B60(s); unless s+0x878 is set (0) sets s+0x130,
// reads a picture (0x302808; none: 0x2FA698(h), s+0 = 1, 0), checks its type against s+0x184 (2 when s+0xE8 is 1, else 1;
// else -1), runs 0x2F91C8(s, 1) / 0x2F9B60(s) (the result: whether that did something, before the last frame only), then
// 0x2FA758(s, s+0x128, s+4), clears s+0x130, h+8 = s+0x128 - s+0xC0, moves s+0x128 and s+4 on, and from the last frame on
// runs the owner's callback s+0x18 (gp s+0x20) as (h, &one, s+0x1C)
#include "decomp_d.h"

PS2X_DECOMP(0x2F95F0, DecodeStreamFrame, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t sp = reg(ctx, 29), h = arg(ctx, 0);
    const uint64_t h64 = reg64(ctx, 4), last = reg64(ctx, 6);
    const uint32_t s = g.ld32(h + 0x40);
    g.st32(s + 0x130, 0);
    const bool early = last == ~0ull || static_cast<int64_t>(reg64(ctx, 5)) < static_cast<int64_t>(last);
    if (g.ld32(s + 8) == 0)
    {
        g.st32(h + 8, 0);
        g.st32(s + 8, 1);
    }
    jal(rdram, ctx, runtime, 0x2F91C8u, {s, 0});
    if (reg64(ctx, 2) != 0 && early)
        jal(rdram, ctx, runtime, 0x2F9B60u, {s});
    if (g.ld32(s + 0x878) != 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(s + 0x130, 1);
    jal(rdram, ctx, runtime, 0x302808u, {s});
    if (reg64(ctx, 2) == 0)
    {
        jal(rdram, ctx, runtime, 0x2FA698u, {h});
        g.st32(s, 1);
        ret(ctx, 0);
        return;
    }
    const uint32_t expected = g.ld32(s + 0xE8) != 1 ? 1u : 2u;
    if (g.ld32(s + 0x184) != expected)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    jal(rdram, ctx, runtime, 0x2F91C8u, {s, 1});
    uint32_t result = 0;
    if (reg64(ctx, 2) != 0 && early)
    {
        jal(rdram, ctx, runtime, 0x2F9B60u, {s});
        if (reg64(ctx, 2) != 0)
            result = 1;
    }
    if (g.ld32(s + 0x878) != 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2FA758u, {s, g.ld32(s + 0x128), g.ld32(s + 4)});
    const uint32_t at = g.ld32(s + 0x128), base = g.ld32(s + 0xC0);
    g.st32(s + 0x130, 0);
    g.st32(h + 8, at - base);
    const uint32_t next = g.ld32(s + 0x128) + 1, count = g.ld32(s + 4) + 1;
    g.st32(s + 0x128, next);
    g.st32(s + 4, count);
    if (!early)
    {
        g.st32(sp, 1);
        const uint32_t owner = h64 != 0 ? g.ld32(h + 0x40) : 0;
        if (owner != 0 && g.ld32(owner + 0x18) != 0)
        {
            const uint32_t fn = g.ld32(owner + 0x18);
            const uint64_t gp = reg64(ctx, 28);
            setReg(ctx, 28, g.ld32(owner + 0x20));
            setReg(ctx, 7, fn); // a3 and t0 as the game leaves them
            setReg(ctx, 8, 12);
            jal(rdram, ctx, runtime, fn, {h, sp, g.ld32(owner + 0x1C)});
            setReg64(ctx, 28, gp);
        }
    }
    ret(ctx, result);
}
