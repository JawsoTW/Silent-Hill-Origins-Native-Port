// 0x146B38 Destroy_146B38(obj, flags): a destructor: vtables +0x3C = 0x690EC8, +0x44 = 0x690F30, +0x34 =
// 0x690EE8, func_17BA68 (0x17BA68)(the player object at *0x33870C, obj->+0x4C) when that is set, *0x3384C8 = 0
// when it is obj, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146B38, Destroy_146B38, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t item = g.ld32(obj + 0x4C);
    g.st32(obj + 0x3C, 0x690EC8u);
    g.st32(obj + 0x44, 0x690F30u);
    g.st32(obj + 0x34, 0x690EE8u);
    if (item != 0)
        call(rdram, ctx, runtime, 0x17BA68u, {g.ld32(0x33870Cu), item, item});
    if (g.ld32(0x3384C8u) == obj)
        g.st32(0x3384C8u, 0);
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
