// 0x126D98 Check1A0A00IfBit6(obj): 0 unless bit 6 of obj->+0xB5C is set; x = 0x102540(obj) when
// obj->+0x2A4 is set, else 0x102530(obj) (their float result); then 1 when 0x1A0A00(obj + 0x320, f12 = x) is
// non-zero (all 64 bits), else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126D98, Check1A0A00IfBit6, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (((g.ld32(obj + 0xB5C) >> 6) & 1) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(obj + 0x2A4) != 0)
        call(rdram, ctx, runtime, 0x102540u); // obj (a0) as it came
    else
        call(rdram, ctx, runtime, 0x102530u, {obj});
    ctx->f[12] = ctx->f[0];
    call(rdram, ctx, runtime, 0x1A0A00u, {obj + 0x320});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
