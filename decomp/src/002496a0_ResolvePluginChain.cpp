// 0x2496A0 ResolvePluginChain(state): clears state +0x14, then calls 0x249428(item, previous, state) for each item
// of the chain at (state +4) -> +8 (next at +8), then for state +4 itself. The first item processed stores its first
// word at state +8. Stops with 0 as soon as 0x249428 fails; otherwise clears state +0x18 and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2496A0, ResolvePluginChain, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t state = arg(ctx, 0);
    g.st32(state + 0x14, 0);
    uint32_t previous = 0;
    for (uint32_t item = g.ld32(g.ld32(state + 4) + 8); item != 0; item = g.ld32(item + 8))
    {
        call(rdram, ctx, runtime, 0x249428u, {item, previous, state});
        if (reg64(ctx, 2) == 0)
            return ret(ctx, 0);
        if (previous == 0)
            g.st32(state + 8, g.ld32(item));
        previous = item;
    }
    const uint32_t last = g.ld32(state + 4);
    call(rdram, ctx, runtime, 0x249428u, {last, previous, state});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    if (previous == 0)
        g.st32(state + 8, g.ld32(last));
    g.st32(state + 0x18, 0);
    ret(ctx, 1);
}
