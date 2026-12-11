// 0x1C1208 FindEntry_1C1208(obj, key): key defaults to 0x18B6C8(*0x338ACC); -1 without a key or when 0x1C12B8(obj,
// key) is 0; otherwise the index of the first of the 17 0x1C-byte entries at 0x3394D8 for which the callback at
// *0x7310B0 returns 0 (with the entry's first word and key), or -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C1208, FindEntry_1C1208, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t key = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        call(rdram, ctx, runtime, 0x18B6C8u, {g.ld32(0x338ACCu)});
        key = reg(ctx, 2);
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    call(rdram, ctx, runtime, 0x1C12B8u, {obj, key});
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    for (uint32_t i = 0; i < 17u; ++i)
    {
        call(rdram, ctx, runtime, g.ld32(0x7310B0u), {g.ld32(0x3394D8u + i * 0x1Cu), key});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, i);
            return;
        }
    }
    ret(ctx, 0xFFFFFFFFu);
}
