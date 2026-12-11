// 0x14F1D0 ReleaseFieldD8_14F1D0(obj): when obj->+0xD8 is set, func_164248 (0x164248)(the object at
// 0x338668, it) and obj->+0xD8 = 0; returns what the call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14F1D0, ReleaseFieldD8_14F1D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0xD8);
    setReg(ctx, 5, held);
    setReg(ctx, 2, 0x340000u);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u)});
        g.st32(obj + 0xD8, 0);
    }
    retVoid(ctx);
}
