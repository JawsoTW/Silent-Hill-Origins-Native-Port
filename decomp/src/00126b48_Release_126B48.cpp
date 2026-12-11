// 0x126B48 Release_126B48(obj): when obj->+0xC70 is set, func_1058A0 (0x1058A0)(it, 1); then func_1FF260
// (0x1FF260)(obj + 0x38, 0x6F8888, 0, 0x8000)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126B48, Release_126B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0xC70);
    if (held == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1058A0u, {held, 1});
    call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8888u, 0, 0x8000});
    retVoid(ctx);
}
