// 0x191390 ReleasePairE0_191390(obj): when obj->+0xE4 is set, func_18F520 (0x18F520)(obj, obj->+0xE0) and
// both are cleared; returns what the call returned, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191390, ReleasePairE0_191390, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t held = g.ld32(obj + 0xE4);
    setReg(ctx, 2, held);
    if (held != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0xE0));
        call(rdram, ctx, runtime, 0x18F520u);
        g.st32(obj + 0xE4, 0);
        g.st32(obj + 0xE0, 0);
    }
    retVoid(ctx);
}
