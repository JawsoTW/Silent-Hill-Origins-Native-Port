// 0x11EA48 Destroy_11EA48(obj, flags): a destructor: vtables +0x3C = 0x68B548 and +0x34 = 0x68B568, the
// item +0x128 removed (func_113C58 (0x113C58)(*0x33830C, obj)) and cleared when set, func_1FEC30 (0x1FEC30)(obj +
// 0x38, message) for the messages 0x6B44E8, 0x6B44F0, 0x6B44F8, 0x6B4500, 0x6B4508, then the base destructor
// func_111978 (0x111978)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11EA48, Destroy_11EA48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x68B548u);
    g.st32(obj + 0x34, 0x68B568u);
    if (g.ld32(obj + 0x128) != 0)
    {
        call(rdram, ctx, runtime, 0x113C58u, {g.ld32(0x33830Cu), obj});
        g.st32(obj + 0x128, 0);
    }
    for (const uint32_t msg : {0x6B44E8u, 0x6B44F0u, 0x6B44F8u, 0x6B4500u, 0x6B4508u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, msg});
    call(rdram, ctx, runtime, 0x111978u, {obj, flags});
    retVoid(ctx);
}
