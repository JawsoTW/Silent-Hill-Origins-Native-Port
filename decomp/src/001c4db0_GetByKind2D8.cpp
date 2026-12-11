// 0x1C4DB0 GetByKind2D8(obj): by the kind at obj+0x2D8 (a jump table at 0x69E930): 0..7 -> the getter at
// 0x17F618 + kind * 0x10 (called with a0 = the jump target, as the game leaves it, and obj); 8 -> the word at
// (obj+0x44)+0x14C; anything else -> 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4DB0, GetByKind2D8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x69E930u;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t kind = g.ld32(obj + 0x2D8u);
    setReg64(ctx, 5, reg64(ctx, 4));
    if (kind >= 9)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 4, g.ld32(kTable + kind * 4u));
    if (kind == 8)
    {
        ret(ctx, g.ld32(g.ld32(obj + 0x44u) + 0x14Cu));
        return;
    }
    call(rdram, ctx, runtime, 0x17F618u + kind * 0x10u);
    retVoid(ctx);
}
