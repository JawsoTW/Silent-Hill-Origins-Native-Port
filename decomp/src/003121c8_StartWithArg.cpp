// 0x3121C8 StartWithArg (obj, x): obj->+8 = x; returns 0 if 0x322228(obj->+0, obj) returns -1, else obj
#include "decomp_d.h"

PS2X_DECOMP(0x3121C8, StartWithArg, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 8, arg(ctx, 1));
    const uint32_t r = jal(rdram, ctx, runtime, 0x322228u, {g.ld32(obj), obj});
    ret(ctx, r == 0xFFFFFFFFu ? 0u : obj);
}
