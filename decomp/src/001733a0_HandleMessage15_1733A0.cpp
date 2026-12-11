// 0x1733A0 HandleMessage15_1733A0(obj, msg): when msg->+0 is obj->+0x44 or obj->+0x68, func_1B0930
// (0x1B0930)(the object at 0x339168, 0x15, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1733A0, HandleMessage15_1733A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), id = g.ld32(arg(ctx, 1));
    setReg(ctx, 2, 0x340000u);
    if (id == g.ld32(o + 0x44) || id == g.ld32(o + 0x68))
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x15, o, 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
