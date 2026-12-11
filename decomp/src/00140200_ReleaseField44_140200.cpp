// 0x140200 ReleaseField44_140200(obj): when obj->+0x44 is set, func_1DAB38 (0x1DAB38)(it) and obj->+0x44 =
// 0; returns what the call returned (v0 is left as it was when there was nothing)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140200, ReleaseField44_140200, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0x44);
    setReg(ctx, 4, held);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x1DAB38u);
        g.st32(obj + 0x44, 0);
    }
    retVoid(ctx);
}
