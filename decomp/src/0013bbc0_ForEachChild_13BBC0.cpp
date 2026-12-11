// 0x13BBC0 ForEachChild_13BBC0(obj, list, on): sets the globals 0x338418 = 0 and 0x33841C = obj + 0xCC, runs
// func_13BAD8 (0x13BAD8) on each entry of list (func_255168 (0x255168)(list, 0x13BAD8, on != 0)), then obj->+0xD0 =
// on
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13BBC0, ForEachChild_13BBC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t on = reg64(ctx, 6);
    g.st32(0x338418u, 0);
    g.st32(0x33841Cu, obj + 0xCC);
    call(rdram, ctx, runtime, 0x255168u, {arg(ctx, 1), 0x13BAD8u, on != 0 ? 1u : 0u});
    g.st32(obj + 0xD0, static_cast<uint32_t>(on));
    retVoid(ctx);
}
