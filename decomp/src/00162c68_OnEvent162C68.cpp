// 0x162C68 OnEvent162C68(obj, p): DoNothing_13C2F0 (0x13C2F0) with the arguments as they came; when *p ==
// the word at 0x6F8880: 0x162928(obj, f12 = (p->+4)->+8 (float)); then obj->+0x1D28 = 1 when *p == obj->+0x1D2C,
// and = 0 when *p == obj->+0x1D34; returns obj->+0x1D34
#include "ps2x_decomp.h"

PS2X_DECOMP(0x162C68, OnEvent162C68, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    call(rdram, ctx, runtime, 0x13C2F0u);
    if (g.ld32(p) == g.ld32(0x6F8880u))
    {
        ctx->f[12] = g.ldf(g.ld32(p + 4) + 8);
        call(rdram, ctx, runtime, 0x162928u, {obj});
    }
    if (g.ld32(p) == g.ld32(obj + 0x1D2C))
        g.st32(obj + 0x1D28, 1);
    const uint32_t key = g.ld32(p), last = g.ld32(obj + 0x1D34);
    if (key == last)
        g.st32(obj + 0x1D28, 0);
    ret(ctx, last);
}
