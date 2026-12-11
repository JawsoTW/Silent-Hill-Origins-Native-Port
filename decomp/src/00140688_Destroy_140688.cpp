// 0x140688 Destroy_140688(obj, flags): a destructor: vtables +0x3C = 0x690AB8 and +0x34 = 0x690AD8,
// func_1FEC30 (0x1FEC30)(obj + 0x38, member) for the members at +0x54, +0x5C, +0x64, func_1FEB08 (0x1FEB08) on each,
// the member destructors func_1FEFB0 (0x1FEFB0)(member, 2) in reverse order, then the base destructor func_140168
// (0x140168)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140688, Destroy_140688, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0x3C, 0x690AB8u);
    g.st32(obj + 0x34, 0x690AD8u);
    for (const uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + at});
    for (const uint32_t at : {0x54u, 0x5Cu, 0x64u})
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + at});
    for (const uint32_t at : {0x64u, 0x5Cu, 0x54u})
        call(rdram, ctx, runtime, 0x1FEFB0u, {obj + at, 2});
    call(rdram, ctx, runtime, 0x140168u, {obj, flags});
    retVoid(ctx);
}
