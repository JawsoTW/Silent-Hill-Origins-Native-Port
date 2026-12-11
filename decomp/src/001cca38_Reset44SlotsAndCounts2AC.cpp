// 0x1CCA38 Reset44SlotsAndCounts2AC(obj, ...): 0x1AEF80(obj, ...) (the base class); if obj+0x260 is set,
// 0x1B6DF0(it, 4); in the object at obj+0x44 (read again for each store) the words at +0x1E0..+0x1EC, +0xF4, +0x2C,
// +0x1D0, +0x1EC and +0x1E8 = 0; the four words at obj+0x2B8 down to obj+0x2AC = 9; obj+0x288 = 0, obj+0x2A8 = 2,
// obj+0x294 = obj+0x290 = obj+0x28C = 0. Returns 2.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CCA38, Reset44SlotsAndCounts2AC, ps2x_decomp::Calls)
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
    for (const uint32_t off : {0xF4u, 0x2Cu, 0x1D0u, 0x1ECu, 0x1E8u})
        g.st32(g.ld32(obj + 0x44u) + off, 0);
    for (uint32_t k = 0; k < 4; ++k)
        g.st32(obj + 0x2B8u - k * 4u, 9);
    g.st32(obj + 0x288u, 0);
    g.st32(obj + 0x2A8u, 2);
    g.st32(obj + 0x294u, 0);
    g.st32(obj + 0x290u, 0);
    g.st32(obj + 0x28Cu, 0);
    ret(ctx, 2);
}
