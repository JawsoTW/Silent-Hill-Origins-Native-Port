// 0x137B30 NameIs3383C8Not3383CC(obj): 0 when obj->+0x1BB0 is set or bit 5 or 6 of obj->+0xB5C is set, or
// StrEqualNoCaseN (0x1971F0)(the word at 0x3383C8, CurEntry98Plus4 (0x1A0860)(obj + 0x320), 9) is non-zero (all
// 64 bits); else 1 when the same with the word at 0x3383CC and 5 is 0, else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x137B30, NameIs3383C8Not3383CC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x1BB0) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t flags = g.ld32(obj + 0xB5C);
    if (((flags >> 5) & 1) != 0 || ((flags >> 6) & 1) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t a = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383C8u), a, 9});
    if (reg64(ctx, 2) != 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t b = call(rdram, ctx, runtime, 0x1A0860u, {obj + 0x320});
    call(rdram, ctx, runtime, 0x1971F0u, {g.ld32(0x3383CCu), b, 5});
    ret(ctx, reg64(ctx, 2) == 0 ? 1u : 0u);
}
