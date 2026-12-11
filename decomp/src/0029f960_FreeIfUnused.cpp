// 0x29F960 FreeIfUnused(block) (C++ library): when block isn't null and its halfword +0x0C (a use count) is 0, tail-
// calls 0x315218 (free) on it; otherwise returns at once.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F960, FreeIfUnused, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t block = arg(ctx, 0);
    if (block == 0)
        return retVoid(ctx);
    const int16_t uses = static_cast<int16_t>(g.ld16(block + 0x0Cu));
    setReg(ctx, 2, static_cast<uint32_t>(static_cast<int32_t>(uses)));
    if (uses != 0)
        return retVoid(ctx);
    call(rdram, ctx, runtime, 0x315218u);
    ctx->pc = reg(ctx, 31);
}
