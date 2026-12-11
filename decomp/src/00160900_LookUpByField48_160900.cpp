// 0x160900 LookUpByField48_160900(obj): when obj->+0x48 is set, obj->+0x4C =
// func_1FC8A0 (0x1FC8A0)(obj + 4, obj->+0x48); returns what that returns, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x160900, LookUpByField48_160900, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t key = g.ld32(obj + 0x48);
    setReg(ctx, 5, key);
    if (key != 0)
    {
        const uint32_t found = call(rdram, ctx, runtime, 0x1FC8A0u, {obj + 4});
        g.st32(obj + 0x4C, found);
    }
    retVoid(ctx);
}
