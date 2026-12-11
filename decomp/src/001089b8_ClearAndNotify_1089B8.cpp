// 0x1089B8 ClearAndNotify_1089B8(obj): when obj->+0x44 is set, func_1B29C8 (0x1B29C8)(the object at 0x339168,
// 0, 0); then obj->+0x44, +0x18 and +0x1C = 0; returns what the call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1089B8, ClearAndNotify_1089B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const bool pending = g.ld32(obj + 0x44) != 0;
    setReg(ctx, 2, 0x340000u);
    if (pending)
        call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 0, 0});
    g.st32(obj + 0x44, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x1C, 0);
    retVoid(ctx);
}
