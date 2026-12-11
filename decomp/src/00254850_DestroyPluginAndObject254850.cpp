// 0x254850 DestroyPluginAndObject254850(obj): calls 0x255918(the word in obj's plugin data (obj plus the offset at gp-0x7A44), obj), then
// 0x2577D0(obj). Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x254850, DestroyPluginAndObject254850, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20);
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t offset = g.ld32(reg(ctx, 28) - 0x7A44u);
    setReg(ctx, 2, o + offset);
    call(rdram, ctx, runtime, 0x255918u, {g.ld32(o + offset), o});
    call(rdram, ctx, runtime, 0x2577D0u, {o});
    setReg64(ctx, 2, obj);
    ctx->pc = reg(ctx, 31);
}
