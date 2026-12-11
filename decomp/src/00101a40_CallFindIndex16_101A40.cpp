// 0x101A40 CallFindIndex16_101A40(obj): FindIndex16 (0x2506E0)(obj->+0xF0, a1 as it came); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101A40, CallFindIndex16_101A40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x2506E0u, {g.ld32(obj + 0xF0)});
    retVoid(ctx);
}
