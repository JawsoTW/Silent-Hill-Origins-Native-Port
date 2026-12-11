// 0x1CEBC0 Reset44SlotsAndScores(obj, ...): 0x1AEF80(obj, ...) (the base class); if obj+0x260 is set, 0x1B6DF0(it,
// 4); in the object h at obj+0x44 (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 =
// 0; obj+0x284 = 5, obj+0x288 = obj+0x268 = obj+0x280 = 0, and the five words at obj+0x27C down to obj+0x26C = 5.
// Returns h (from the store before the last).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CEBC0, Reset44SlotsAndScores, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u);
    const uint32_t part = g.ld32(obj + 0x260u);
    setReg(ctx, 4, part);
    setReg(ctx, 5, 4);
    if (part != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    const uint32_t h = g.ld32(obj + 0x44u);
    g.st32(h + 0x2Cu, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 0);
    g.st32(obj + 0x284u, 5);
    g.st32(obj + 0x288u, 0);
    g.st32(obj + 0x268u, 0);
    g.st32(obj + 0x280u, 0);
    for (uint32_t k = 0; k < 5; ++k)
        g.st32(obj + 0x27Cu - k * 4u, 5);
    ret(ctx, h);
}
