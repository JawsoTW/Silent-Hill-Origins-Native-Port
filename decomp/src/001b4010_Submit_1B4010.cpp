// 0x1B4010 Submit_1B4010(p): with p, sets bits 0x3300 of p+0x50 (clearing 0xFF00) and calls *0x730FE8(1, p[0]);
// without, *0x730FE8(1, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B4010, Submit_1B4010, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 0);
    setReg(ctx, 7, p);
    if (reg64(ctx, 4) != 0)
    {
        g.st32(p + 0x50u, (g.ld32(p + 0x50u) & 0xFFFF00FFu) | 0x3300u);
        setReg(ctx, 6, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, g.ld32(p)});
    }
    else
    {
        setReg(ctx, 3, 0x730000u);
        call(rdram, ctx, runtime, g.ld32(0x730FE8u), {1, 0});
    }
    retVoid(ctx);
}
