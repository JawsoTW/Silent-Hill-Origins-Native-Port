// 0x2A3C38 ReadOrFallback (obj, x, n): when bit 1 of obj->+0 is clear, returns 0x29B520(obj, x, n); else 0x313AD0(x, 1, n,
// obj->+0x58) with the result zero-extended
#include "decomp_d.h"

PS2X_DECOMP(0x2A3C38, ReadOrFallback, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (((g.ld32(obj) >> 1) & 1u) == 0)
    {
        jal(rdram, ctx, runtime, 0x29B520u);
        retVoid(ctx);
        return;
    }
    const uint32_t r = jal(rdram, ctx, runtime, 0x313AD0u, {arg(ctx, 1), 1u, arg(ctx, 2), g.ld32(obj + 0x58)});
    setReg64(ctx, 2, r);
    retVoid(ctx);
}
