// 0x174828 HandleMessage10_174828(obj, msg): first the base class (func_13C2F0 (0x13C2F0)(obj,
// msg)), then when msg->+0 is obj->+0x44 (its own id), func_1B0930 (0x1B0930)(the object at 0x339168, 0x10, obj, 1,
// 1)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174828, HandleMessage10_174828, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t msg = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t own = g.ld32(static_cast<uint32_t>(obj) + 0x44);
    setReg(ctx, 2, own);
    if (g.ld32(msg) == own)
    {
        setReg64(ctx, 6, obj);
        setReg64(ctx, 8, 1);
        call(rdram, ctx, runtime, 0x1B0930u, {g.ld32(0x339168u), 0x10, static_cast<uint32_t>(obj), 1});
    }
    retVoid(ctx);
}
