// 0x15D170 ReleaseField4_15D170(obj): when obj->+0x4 is set, func_164248 (0x164248)(the object at 0x338668,
// it), obj->+0x4 = 0 and returns 1; else returns 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D170, ReleaseField4_15D170, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 4);
    setReg(ctx, 5, held);
    setReg64(ctx, 2, 0);
    if (held != 0)
    {
        call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u)});
        g.st32(obj + 4, 0);
        setReg(ctx, 2, 1);
    }
    retVoid(ctx);
}
