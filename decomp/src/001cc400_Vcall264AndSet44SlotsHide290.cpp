// 0x1CC400 Vcall264AndSet44SlotsHide290(obj): obj+0x20 = 0. With h = the word at obj+0x264: calls the virtual function
// in the slot at +0x40 (if obj+0x268 is set) or +0x48 (if not) of h's table (word at h+0x34): {s16 this-adjust,
// function}, as fn(h + adjust, h). Then in the object at obj+0x44 (read again for each store) the words at
// +0x1E0..+0x1EC, +0xF4, +0x2C and +0x1D0 = 1. If obj+0x290 is set it is cleared and 0x174FF0(h word at obj+0x264).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC400, Vcall264AndSet44SlotsHide290, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x20u, 0);
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 5, h);
    const uint32_t slot = g.ld32(obj + 0x268u) != 0 ? 0x40u : 0x48u;
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + slot));
    const uint32_t fn = g.ld32(table + slot + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + i * 4u + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    const uint32_t shown = g.ld32(obj + 0x290u);
    if (shown == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(obj + 0x264u));
    setReg(ctx, 5, 8); // the loop's counter and stored 1 are still in a1 / a2
    setReg(ctx, 6, 1);
    g.st32(obj + 0x290u, 0);
    call(rdram, ctx, runtime, 0x174FF0u);
    retVoid(ctx);
}
