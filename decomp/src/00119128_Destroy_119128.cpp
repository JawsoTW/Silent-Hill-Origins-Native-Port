// 0x119128 Destroy_119128(obj, flags): a destructor: vtables +0x3C = 0x68AD30 and +0x34 = 0x68AD50, frees
// +0x208 (left as it is) and +0x2B4 (then 0) when set (func_2022E0 (0x2022E0)), func_1969C0 (0x1969C0)(obj + 0xA8,
// 2), then the base destructor func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x119128, Destroy_119128, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t a = g.ld32(obj + 0x208);
    g.st32(obj + 0x3C, 0x68AD30u);
    g.st32(obj + 0x34, 0x68AD50u);
    if (a != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {a});
    if (g.ld32(obj + 0x2B4) != 0)
    {
        call(rdram, ctx, runtime, 0x2022E0u, {g.ld32(obj + 0x2B4)});
        g.st32(obj + 0x2B4, 0);
    }
    call(rdram, ctx, runtime, 0x1969C0u, {obj + 0xA8, 2});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
