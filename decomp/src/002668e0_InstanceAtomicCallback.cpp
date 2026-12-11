// 0x2668E0 InstanceAtomicCallback(obj, params): skips objects whose geometry (obj +8 -> +0x18) has flag 0x1000000
// (+8). Otherwise takes the word at the geometry's plugin offset (0x67E6E8), calls 0x260F58(obj, geometry) and then
// 0x2671A8(obj +0x2C, that word, *params). Always returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2668E0, InstanceAtomicCallback, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x40);
    const uint32_t obj = arg(ctx, 0), params = arg(ctx, 1);
    const uint32_t geometry = g.ld32(g.ld32(obj + 8) + 0x18);
    if ((g.ld32(geometry + 8) & 0x1000000u) == 0)
    {
        const uint32_t word = g.ld32(geometry + g.ld32(0x67E6E8u));
        call(rdram, ctx, runtime, 0x260F58u, {obj, geometry});
        call(rdram, ctx, runtime, 0x2671A8u, {g.ld32(obj + 0x2C), word, g.ld32(params)});
    }
    ret(ctx, 1);
}
