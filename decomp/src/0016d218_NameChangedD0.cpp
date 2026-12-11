// 0x16D218 NameChangedD0(obj): 1 when obj->+0xD0 is 0 or its first byte is 0; else 1 when
// 0x190E98(the word at 0x338B2C, obj->+0xD0) differs from obj->+0xD4 (all 64 bits), else 0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16D218, NameChangedD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t s = g.ld32(obj + 0xD0);
    if (s == 0 || g.ld8(s) == 0)
    {
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x190E98u, {g.ld32(0x338B2Cu), s});
    ret(ctx, sext(g.ld32(obj + 0xD4)) != reg64(ctx, 2) ? 1u : 0u);
}
