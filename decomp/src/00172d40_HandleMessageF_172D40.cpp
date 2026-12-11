// 0x172D40 HandleMessageF_172D40(obj, msg): when msg->+0 is obj->+0x44, func_1B0930 (0x1B0930)(the object at
// 0x339168, 0xF, obj, 1, 1); when it is obj->+0x8C, func_172910 (0x172910)(obj, msg); else func_176148
// (0x176148)(obj,
// msg) (the base class)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x172D40, HandleMessageF_172D40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj), id = g.ld32(arg(ctx, 1));
    setReg(ctx, 3, id);
    if (id == g.ld32(o + 0x44))
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0xF, o, 1});
    }
    else if (id == g.ld32(o + 0x8C))
    {
        call(rdram, ctx, runtime, 0x172910u);
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
