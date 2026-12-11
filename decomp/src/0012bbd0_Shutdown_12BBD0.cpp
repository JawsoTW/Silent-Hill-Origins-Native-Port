// 0x12BBD0 Shutdown_12BBD0(obj): func_126B98 (0x126B98)(obj + 0x40), func_188438 (0x188438)(obj),
// func_1A1768 (0x1A1768)(obj + 0x1510, 0, 0), then when p = obj->+0x2860 is set p->+0x58 goes down by one (not below
// 0); obj->+0x2860 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BBD0, Shutdown_12BBD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x126B98u, {obj + 0x40});
    call(rdram, ctx, runtime, 0x188438u, {obj});
    call(rdram, ctx, runtime, 0x1A1768u, {obj + 0x1510, 0, 0});
    const uint32_t p = g.ld32(obj + 0x2860);
    setReg(ctx, 3, p);
    if (p != 0)
    {
        const int32_t count = static_cast<int32_t>(g.ld32(p + 0x58)) - 1;
        setReg(ctx, 2, static_cast<uint32_t>(count));
        g.st32(p + 0x58, static_cast<uint32_t>(count));
        if (count < 0)
            g.st32(p + 0x58, 0);
    }
    g.st32(obj + 0x2860, 0);
    retVoid(ctx);
}
