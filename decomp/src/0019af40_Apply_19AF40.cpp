// 0x19AF40 Apply_19AF40(obj): p = func_1D9928 (0x1D9928)(obj); p->+0 and obj->+0x44 = obj->+0xB0; when
// obj->+0x8C is set, func_2EAD20 (0x2EAD20)(func_1D9908 (0x1D9908)(), p)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19AF40, Apply_19AF40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = call(rdram, ctx, runtime, 0x1D9928u);
    g.st32(p, g.ld32(obj + 0xB0));
    g.st32(obj + 0x44, g.ld32(obj + 0xB0));
    setReg(ctx, 2, g.ld32(obj + 0x8C));
    if (g.ld32(obj + 0x8C) != 0)
    {
        const uint32_t r = call(rdram, ctx, runtime, 0x1D9908u, {obj});
        call(rdram, ctx, runtime, 0x2EAD20u, {r, p});
    }
    retVoid(ctx);
}
