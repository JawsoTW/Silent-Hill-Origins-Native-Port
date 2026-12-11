// 0x138D58 DropTarget_138D58(obj): with t = obj->+0x1AB0: when func_25E8F8 (0x25E8F8)(t) says so,
// func_17BAD0 (0x17BAD0)(the object at 0x33870C, t) and func_22B5A8 (0x22B5A8)(t, 0); then func_2577D0
// (0x2577D0)(t) and obj->+0x1AB0 = 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138D58, DropTarget_138D58, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x1AB0)}) != 0)
    {
        call(rdram, ctx, runtime, 0x17BAD0u, {g.ld32(0x33870Cu), g.ld32(obj + 0x1AB0)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x1AB0), 0});
    }
    call(rdram, ctx, runtime, 0x2577D0u, {g.ld32(obj + 0x1AB0)});
    g.st32(obj + 0x1AB0, 0);
    retVoid(ctx);
}
