// 0x1615B8 OnEvent1615B8(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; *p ==
// obj->+0x94 with state obj->+0xAC 0: state 1, +0xB0 = 0; then *p != obj->+0x9C: returns obj->+0x9C; state 2:
// state 3, +0xB0 = 1.0 (f0 = 1.0), returns 1; state 1: state 3, returns 3; else returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1615B8, OnEvent1615B8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) == g.ld32(obj + 0x94) && g.ld32(obj + 0xAC) == 0)
    {
        g.st32(obj + 0xB0, 0);
        g.st32(obj + 0xAC, 1);
    }
    const uint32_t key = g.ld32(p), k2 = g.ld32(obj + 0x9C);
    if (key != k2)
    {
        ret(ctx, k2);
        return;
    }
    const uint32_t state = g.ld32(obj + 0xAC);
    if (state == 2)
    {
        g.st32(obj + 0xAC, 3);
        g.stf(obj + 0xB0, 1.0f);
        ctx->f[0] = 1.0f;
        ret(ctx, 1);
        return;
    }
    if (state != 1)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0xAC, 3);
    ret(ctx, 3);
}
