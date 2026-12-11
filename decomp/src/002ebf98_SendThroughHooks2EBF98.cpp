// 0x2EBF98 SendThroughHooks2EBF98 (hooks, dst, value): when hooks is set, a lookup hook gives a record whose +4 points at a source pointer; when that
// is set, 0x2E8E00(dst, source, value, 4, 0, 0, 0, 0) copies through it. Hook 1: +0x1398 called with (value, +0x139C).
// Without it, hook 2: +0x1384 (only when +0x1390 is set too) called with (value / 4, +0x1388), and then dst must be
// set and 0x3215A0(0) runs first. a2 and the rest go to the hooks as they came in
#include "decomp_d.h"

PS2X_DECOMP(0x2EBF98, SendThroughHooks2EBF98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t hooks = arg(ctx, 0), dst = arg(ctx, 1), value = arg(ctx, 2);
    if (hooks == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t first = g.ld32(hooks + 0x1398);
    if (first != 0)
    {
        const uint32_t rec = jal(rdram, ctx, runtime, first, {value, g.ld32(hooks + 0x139C)});
        const uint32_t source = g.ld32(g.ld32(rec + 4));
        if (source != 0)
            jal(rdram, ctx, runtime, 0x2E8E00u, {dst, source, value, 4, 0, 0, 0, 0});
        retVoid(ctx);
        return;
    }
    const uint32_t second = g.ld32(hooks + 0x1384);
    if (second == 0 || g.ld32(hooks + 0x1390) == 0)
    {
        ret(ctx, 0); // v0 is the hook word just read, 0
        return;
    }
    const uint32_t rec = jal(rdram, ctx, runtime, second, {value >> 2, g.ld32(hooks + 0x1388)});
    const uint32_t source = g.ld32(g.ld32(rec + 4));
    if (source != 0 && dst != 0)
    {
        jal(rdram, ctx, runtime, 0x3215A0u, {0});
        jal(rdram, ctx, runtime, 0x2E8E00u, {dst, source, value, 4, 0, 0, 0, 0});
    }
    retVoid(ctx);
}
