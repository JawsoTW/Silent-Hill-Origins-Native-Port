// 0x1618A0 OnEvent1618A0(obj, ev): DoNothing_13C2F0 (0x13C2F0) first (the arguments as they came); when
// *ev is obj->+0x48 and the state obj->+0x64 is 0: state 1 and obj->+0x68 = 0; then unless *ev is obj->+0x50
// (returns that word): state 2 becomes 3 with obj->+0x68 = 1.0, state 1 becomes 3 (returns 3), else returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1618A0, OnEvent1618A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ev = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(ev) == g.ld32(obj + 0x48) && g.ld32(obj + 0x64) == 0)
    {
        g.st32(obj + 0x68, 0);
        g.st32(obj + 0x64, 1);
    }
    const uint32_t other = g.ld32(obj + 0x50);
    if (g.ld32(ev) != other)
    {
        ret(ctx, other);
        return;
    }
    if (g.ld32(obj + 0x64) == 2)
    {
        g.st32(obj + 0x64, 3);
        g.stf(obj + 0x68, 1.0f);
        ctx->f[0] = 1.0f;
    }
    if (g.ld32(obj + 0x64) != 1)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0x64, 3);
    ret(ctx, 3);
}
