// 0x137BD0 NameIs3383D0Or3383D4(obj): 1 when StrEqualNoCaseN (0x1971F0)(the word at 0x3383D0,
// CurEntry98Plus4 (0x1A0860)(obj + 0x320), 11) is non-zero (all 64 bits); else 1 when the same with the word at
// 0x3383D4 and 10 is non-zero, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137BD0, NameIs3383D0Or3383D4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t a = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383D0u), a, 11});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t b = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383D4u), b, 10});
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
