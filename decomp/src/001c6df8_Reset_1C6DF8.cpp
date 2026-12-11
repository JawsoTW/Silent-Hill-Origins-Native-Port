// 0x1C6DF8 Reset_1C6DF8(obj): clears +0x20, sets the flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C,
// +0x1D0) to 1, re-applies each of the six channels set at +0x278 (0x173488(+0x264's, channel)) and, when +0x274 is
// set, stops the object at +0x264 (virtual method at vtable (+0x34) +0x4C, this adjusted by the short at +0x48) and
// clears +0x274. v0 is what the game leaves.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6DF8, Reset_1C6DF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 6, 1); // a2 = 1 stays until the first call
    g.st32(obj + 0x20u, 0);
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 1);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 1);
    for (uint32_t i = 0; i < 6; ++i)
        if (g.ld32(obj + 0x278u + 4u * i) != 0)
            call(rdram, ctx, runtime, 0x173488u, {g.ld32(obj + 0x264u), i});
    if (g.ld32(obj + 0x274u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t target = g.ld32(obj + 0x264u);
    const uint32_t vtable = g.ld32(target + 0x34u);
    setReg(ctx, 5, target);
    call(rdram, ctx, runtime, g.ld32(vtable + 0x4Cu),
         {target + static_cast<uint32_t>(static_cast<int16_t>(g.ld16(vtable + 0x48u)))});
    g.st32(obj + 0x274u, 0);
    retVoid(ctx);
}
