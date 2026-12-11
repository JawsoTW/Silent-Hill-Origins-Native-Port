// 0x108950 SetField1CAndNotify_108950(obj, value): obj->+0x1C = value, obj->+0x28 = 0, then func_1B29C8
// (0x1B29C8)(the object at 0x339168, 1, 2); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x108950, SetField1CAndNotify_108950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x340000u);
    g.st32(obj + 0x1C, arg(ctx, 1));
    g.st32(obj + 0x28, 0);
    call(rdram, ctx, runtime, 0x1B29C8u, {g.ld32(0x339168u), 1, 2});
    retVoid(ctx);
}
