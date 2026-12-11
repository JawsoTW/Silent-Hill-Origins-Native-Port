// 0x1F8C00 MakeRef_1FA780(a, obj, c): p = 0x1FA780(a, c) (0 -> returns 0); with s = the u16 at p+0x298: *p = the
// low word at 0x1F8AF8(s, obj, 0) when slot s of obj has a kind (byte at obj+0x29C+s), else obj+0; then *p += p+8.
// Returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8C00, MakeRef_1FA780, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    setReg64(ctx, 5, reg64(ctx, 6));
    call(rdram, ctx, runtime, 0x1FA780u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t p = reg(ctx, 2);
    const uint32_t s = g.ld16(p + 0x298u);
    setReg(ctx, 5, obj);
    if (g.ld8(obj + s + 0x29Cu) != 0)
    {
        call(rdram, ctx, runtime, 0x1F8AF8u, {s, obj, 0u});
        g.st32(p, static_cast<uint32_t>(g.ld64(reg(ctx, 2))));
    }
    else
        g.st32(p, g.ld32(obj));
    g.st32(p, g.ld32(p) + g.ld32(p + 8u));
    ret(ctx, p);
}
