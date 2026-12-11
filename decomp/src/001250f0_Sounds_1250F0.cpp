// 0x1250F0 Sounds_1250F0(on, code): only for code 0xFFFF: with on set, the 16 sounds 0x6B45E0..0x6B4658 are
// loaded (func_1FEF98 (0x1FEF98)) and *0x6B4660 = func_1FC9A8 (0x1FC9A8)(0x68C4A0); with on 0 they are released last
// to first (func_1FEFB0 (0x1FEFB0)(sound, 2))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1250F0, Sounds_1250F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t on = arg(ctx, 0), code = arg(ctx, 1);
    if (code != 0xFFFF)
    {
        ret(ctx, 0xFFFF);
        return;
    }
    if (on != 0)
    {
        for (uint32_t h = 0x6B45E0u; h <= 0x6B4658u; h += 8)
            call(rdram, ctx, runtime, 0x1FEF98u, {h});
        const uint32_t v = call(rdram, ctx, runtime, 0x1FC9A8u, {0x68C4A0u});
        g.st32(0x6B4660u, v);
        ret(ctx, v);
        return;
    }
    uint32_t v0 = 0;
    for (uint32_t h = 0x6B4658u; h >= 0x6B45E0u; h -= 8)
        v0 = call(rdram, ctx, runtime, 0x1FEFB0u, {h, 2});
    ret(ctx, v0);
}
