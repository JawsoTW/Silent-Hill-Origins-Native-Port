// 0x14D0C8 Finish_14D0C8(obj, a1, x): func_14D180 (0x14D180)(obj, a1, x); with s = 2 when obj->+0x150 is
// set, else x: when obj->+0x14 is set func_104498 (0x104498)(it, s) and func_104D18 (0x104D18)(it); then
// func_14C950 (0x14C950)(obj, obj + 0x38) and the 0x18 bytes at obj + 0x38 cleared (memset 0x3124F4)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x14D0C8, Finish_14D0C8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a1 = arg(ctx, 1), x = arg(ctx, 2);
    call(rdram, ctx, runtime, 0x14D180u, {obj, a1, x});
    const uint32_t s = g.ld32(obj + 0x150) != 0 ? 2u : x;
    if (g.ld32(obj + 0x14) != 0)
    {
        call(rdram, ctx, runtime, 0x104498u, {g.ld32(obj + 0x14), s});
        call(rdram, ctx, runtime, 0x104D18u, {g.ld32(obj + 0x14)});
    }
    call(rdram, ctx, runtime, 0x14C950u, {obj, obj + 0x38});
    call(rdram, ctx, runtime, 0x3124F4u, {obj + 0x38, 0, 0x18});
    retVoid(ctx);
}
