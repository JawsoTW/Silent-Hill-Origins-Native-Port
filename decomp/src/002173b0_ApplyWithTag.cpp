// 0x2173B0 ApplyWithTag(obj, a, b, tag, c, f12 = value): when 0x2176F0 (same arguments) agrees, runs 0x2175B8(obj),
// copies +0x1C to +0x278 and, unless the 4-byte tag equals the current one (+0x27C, both set), makes tag the
// current one (+0x27C and +0x284); then 0x2157B8(obj, a, b, tag, c, value) gives the result. 0 otherwise.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2173B0, ApplyWithTag, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), tag = arg(ctx, 3), c = arg(ctx, 4);
    const float value = ctx->f[12]; // kept in f20 across the calls, as the game does
    if (call(rdram, ctx, runtime, 0x2176F0u, {}) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x2175B8u, {obj});
    g.st32(obj + 0x278u, g.ld32(obj + 0x1Cu));
    const uint32_t current = g.ld32(obj + 0x27Cu);
    bool same = false;
    if (tag != 0 && current != 0)
        same = g.ld8(tag + 0u) == g.ld8(current + 0u) && g.ld8(tag + 1u) == g.ld8(current + 1u) &&
               g.ld8(tag + 2u) == g.ld8(current + 2u) && g.ld8(tag + 3u) == g.ld8(current + 3u);
    if (!same)
    {
        g.st32(obj + 0x27Cu, tag);
        g.st32(obj + 0x284u, tag);
    }
    ctx->f[12] = value;
    call(rdram, ctx, runtime, 0x2157B8u, {obj, a, b, tag, c});
    retVoid(ctx);
}
