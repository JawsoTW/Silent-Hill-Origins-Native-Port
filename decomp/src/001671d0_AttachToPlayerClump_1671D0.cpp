// 0x1671D0 AttachToPlayerClump_1671D0(obj): picks the player's (the word 0x33870C ->+0xC) clump: its +0x5C, not in
// mode 3 (+0xC0), else its +0x58; obj->+0x68 = it and AttachTo0AtGp7A04 (0x25E4B0)(it, obj->+0x20); then when
// obj->+0x24 is set, func_25E578 (0x25E578)(the player's +0x5C or, when that is 0, obj->+0x60, obj->+0x24)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1671D0, AttachToPlayerClump_1671D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t player = g.ld32(g.ld32(0x33870Cu) + 0xC);
    g.st32(obj + 0x68, g.ld32(player + 0x5C));
    if (g.ld32(player + 0xC0) == 3)
        g.st32(obj + 0x68, 0);
    if (g.ld32(obj + 0x68) == 0)
        g.st32(obj + 0x68, g.ld32(player + 0x58));
    call(rdram, ctx, runtime, 0x25E4B0u, {g.ld32(obj + 0x68), g.ld32(obj + 0x20)});
    const uint32_t extra = g.ld32(obj + 0x24);
    if (extra == 0)
    {
        retVoid(ctx);
        return;
    }
    uint32_t target = g.ld32(player + 0x5C);
    if (target == 0)
        target = g.ld32(obj + 0x60);
    call(rdram, ctx, runtime, 0x25E578u, {target, extra});
    retVoid(ctx);
}
