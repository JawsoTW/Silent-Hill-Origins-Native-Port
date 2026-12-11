// 0x206100 GetValueByKind(obj): by the kind at obj+0: 1 or 2 -> the word at (obj+0xC)+0x10; 3 -> obj+0xC;
// 4 -> 0x2065F8(obj); anything else -> 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206100, GetValueByKind, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t kind = static_cast<int32_t>(g.ld32(obj));
    setReg(ctx, 5, static_cast<uint32_t>(kind));
    if (kind == 3)
    {
        ret(ctx, g.ld32(obj + 0xCu));
        return;
    }
    if (kind == 1 || kind == 2)
    {
        ret(ctx, g.ld32(g.ld32(obj + 0xCu) + 0x10u));
        return;
    }
    if (kind == 4)
    {
        call(rdram, ctx, runtime, 0x2065F8u);
        retVoid(ctx);
        return;
    }
    ret(ctx, 0);
}
