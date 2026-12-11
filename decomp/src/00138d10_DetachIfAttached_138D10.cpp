// 0x138D10 DetachIfAttached_138D10(obj): when GetAtGpOffset_25E8F8 (0x25E8F8)(obj->+0x1AB0) is set,
// FindThenApply_17BAD0 (0x17BAD0)(the scene at 0x33870C, obj->+0x1AB0) and Reparent_22B5A8 (0x22B5A8)(obj->+0x1AB0,
// 0); returns what the last call returned
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138D10, DetachIfAttached_138D10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t found = call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(obj + 0x1AB0)});
    setReg(ctx, 2, 0x340000u);
    if (found != 0)
    {
        setReg(ctx, 5, g.ld32(obj + 0x1AB0));
        call(rdram, ctx, runtime, 0x17BAD0u, {g.ld32(0x33870Cu)});
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(obj + 0x1AB0), 0});
    }
    retVoid(ctx);
}
