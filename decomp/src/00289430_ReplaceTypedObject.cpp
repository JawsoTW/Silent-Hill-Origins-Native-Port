// 0x289430 ReplaceTypedObject(old, new): new when it is old; otherwise lets old's type handler (type +0, jump table
// 0x6ACD80 in the game: 1 -> 0x28B770, 2 -> 0x28D2B0, 3 -> 0x289AD0, 4 -> 0x290E70; 0 and 5 up: none) see it, or when
// old is null makes one (0x2894F0), then returns 0x289298(old, new).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x289430, ReplaceTypedObject, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    uint32_t old = arg(ctx, 0);
    const uint32_t replacement = arg(ctx, 1);
    if (replacement == old)
        return ret(ctx, old);
    if (old == 0)
        old = call(rdram, ctx, runtime, 0x2894F0u);
    else
    {
        static const uint32_t kHandler[5] = {0, 0x28B770u, 0x28D2B0u, 0x289AD0u, 0x290E70u};
        const uint32_t type = g.ld32(old);
        if (type < 5u && kHandler[type] != 0)
        {
            setReg(ctx, 3, 0x6ACD80u + type * 4u);
            call(rdram, ctx, runtime, kHandler[type], {old});
        }
    }
    call(rdram, ctx, runtime, 0x289298u, {old, replacement});
    ctx->pc = reg(ctx, 31);
}
