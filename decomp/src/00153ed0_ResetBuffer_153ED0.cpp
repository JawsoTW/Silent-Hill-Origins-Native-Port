// 0x153ED0 ResetBuffer_153ED0(obj, a, b): obj->+0x7C = a; frees obj->+0x84 (func_2022E0 (0x2022E0)); then
// obj->+0x50 = b, obj->+0x4C = 1, obj->+0x84 = 0; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x153ED0, ResetBuffer_153ED0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), b = arg(ctx, 2);
    g.st32(obj + 0x7C, arg(ctx, 1));
    call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x84)});
    g.st32(obj + 0x50, b);
    g.st32(obj + 0x4C, 1);
    g.st32(obj + 0x84, 0);
    ret(ctx, 1);
}
