// 0x169F60 Step_169F60(obj): func_16A060 (0x16A060)(0x6943F0, 0, obj->+0x60, obj->+0x5C); then counts +0x60
// up, and when it reaches +0x5C calls func_169FB8 (0x169FB8)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169F60, Step_169F60, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x16A060u, {0x6943F0u, 0, g.ld32(obj + 0x60), g.ld32(obj + 0x5C)});
    const uint32_t n = g.ld32(obj + 0x60) + 1;
    g.st32(obj + 0x60, n);
    setReg(ctx, 2, n);
    if (!(n < g.ld32(obj + 0x5C)))
        call(rdram, ctx, runtime, 0x169FB8u, {obj});
    retVoid(ctx);
}
