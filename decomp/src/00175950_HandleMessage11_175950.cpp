// 0x175950 HandleMessage11_175950(obj, msg): when msg->+0 is obj->+0x44 (its own id), func_1B0930
// (0x1B0930)(the object at 0x339168, 0x11, obj, 1, 1); else func_176148 (0x176148)(obj, msg) (the base class);
// returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x175950, HandleMessage11_175950, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 3, own);
    setReg(ctx, 2, 0x340000u);
    if (g.ld32(arg(ctx, 1)) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x11, static_cast<uint32_t>(obj), 1});
    }
    else
    {
        call(rdram, ctx, runtime, 0x176148u);
    }
    retVoid(ctx);
}
