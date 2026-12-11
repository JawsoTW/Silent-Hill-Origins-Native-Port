// 0x174FA0 Update80_174FA0(obj): when obj->+0x80 is set, func_10F1F0 (0x10F1F0)(obj + 0x5C, it, the position
// from GetPart40_13C330 (0x13C330)(obj))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174FA0, Update80_174FA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, g.ld32(obj + 0x80));
    if (g.ld32(obj + 0x80) != 0)
    {
        const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u);
        call(rdram, ctx, runtime, 0x10F1F0u, {obj + 0x5C, g.ld32(obj + 0x80), pos});
    }
    retVoid(ctx);
}
