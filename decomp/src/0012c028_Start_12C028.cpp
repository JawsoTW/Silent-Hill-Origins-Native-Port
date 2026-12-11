// 0x12C028 Start_12C028(obj, a, b, c, d, f): with e = 1, or d when method 0xB0 of the member at obj + 0x84
// (vtable at +0x88) with (the member) returns 0: func_123F00 (0x123F00)(obj + 0x40, a, b, c, e) with f
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12C028, Start_12C028, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3), d = arg(ctx, 4);
    const float f = ctx->f[12];
    const uint32_t m = obj + 0x84;
    const uint32_t vtable = g.ld32(m + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xB0));
    const uint32_t method = g.ld32(vtable + 0xB4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {m + delta, m});
    const uint32_t e = reg(ctx, 2) == 0 ? d : 1u;
    ctx->f[12] = f;
    call(rdram, ctx, runtime, 0x123F00u, {obj + 0x40, a, b, c, e});
    retVoid(ctx);
}
