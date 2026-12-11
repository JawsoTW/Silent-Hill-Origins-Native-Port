// 0x178BA0 ReplaceChild_178BA0(obj, a, b, c, d): releases the child obj->+0x7C (ReleaseAndClearC_199710 (0x199710)(the
// word 0x338BC4, it)) when set, then +0x6C = 0; when a is set, +0x7C = NewChild_199690 (0x199690)(the word 0x338BC4, a, b,
// c, d)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x178BA0, ReplaceChild_178BA0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t a = reg64(ctx, 5), b = reg64(ctx, 6), c = reg64(ctx, 7), d = reg64(ctx, 8);
    const uint32_t child = g.ld32(obj + 0x7C);
    if (child != 0)
    {
        call(rdram, ctx, runtime, 0x199710u, {g.ld32(0x338BC4u), child});
        g.st32(obj + 0x6C, 0);
    }
    setReg(ctx, 2, 0x340000u);
    if (a == 0)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 4, g.ld32(0x338BC4u));
    setReg64(ctx, 5, a);
    setReg64(ctx, 6, b);
    setReg64(ctx, 7, c);
    setReg64(ctx, 8, d);
    g.st32(obj + 0x7C, call(rdram, ctx, runtime, 0x199690u));
    retVoid(ctx);
}
