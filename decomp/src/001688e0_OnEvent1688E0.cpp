// 0x1688E0 OnEvent1688E0(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; obj->+0x50 =
// 1 when *p == obj->+0x74, then = 0 when *p == obj->+0x7C; when *p is the word at 0x6F8880 or at 0x6F8898: returns
// 0x168968(obj, f12 = (p->+4)->+8 (float)), else returns 0x700000 (an address's upper half, as the code leaves it)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1688E0, OnEvent1688E0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) == g.ld32(obj + 0x74))
        g.st32(obj + 0x50, 1);
    if (g.ld32(p) == g.ld32(obj + 0x7C))
        g.st32(obj + 0x50, 0);
    const uint32_t key = g.ld32(p);
    if (key != g.ld32(0x6F8880u) && key != g.ld32(0x6F8898u))
    {
        ret(ctx, 0x700000u);
        return;
    }
    ctx->f[12] = g.ldf(g.ld32(p + 4) + 8);
    call(rdram, ctx, runtime, 0x168968u, {obj});
    retVoid(ctx);
}
