// 0x140168 Destroy_140168(obj, flags): a destructor: vtables +0x3C = 0x690A18 and +0x34 = 0x690A38,
// func_141108 (0x141108)(obj->+0x44), func_140200 (0x140200)(obj), func_1DAB38 (0x1DAB38)(obj->+0x44) when it is
// set, then the base destructor func_13C210 (0x13C210)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x140168, Destroy_140168, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t first = g.ld32(obj + 0x44);
    g.st32(obj + 0x3C, 0x690A18u);
    g.st32(obj + 0x34, 0x690A38u);
    call(rdram, ctx, runtime, 0x141108u, {first});
    call(rdram, ctx, runtime, 0x140200u, {obj});
    if (g.ld32(obj + 0x44) != 0)
        call(rdram, ctx, runtime, 0x1DAB38u, {g.ld32(obj + 0x44)});
    call(rdram, ctx, runtime, 0x13C210u, {obj, flags});
    retVoid(ctx);
}
