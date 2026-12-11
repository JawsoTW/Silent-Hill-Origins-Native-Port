// 0x1BE628 Capture_1BE628(obj, x): by the flags at obj+0x10 / +0x14 / +0x18: +0x5C = 0x18F650(*0x338B2C); +0x60 =
// 0x191148(*0x338B2C, x) when x+0x54 is 14, else whether (*0x338B2C)+0x6C is x; +0x64 = x+0x68.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE628, Capture_1BE628, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), x = arg(ctx, 1);
    if (g.ld32(obj + 0x10u) != 0)
        g.st32(obj + 0x5Cu, call(rdram, ctx, runtime, 0x18F650u, {g.ld32(0x338B2Cu)}));
    if (g.ld32(obj + 0x14u) != 0)
    {
        if (g.ld32(x + 0x54u) == 14u)
            g.st32(obj + 0x60u, call(rdram, ctx, runtime, 0x191148u, {g.ld32(0x338B2Cu), x}));
        else
        {
            const uint32_t w = g.ld32(0x338B2Cu);
            setReg(ctx, 4, w);
            g.st32(obj + 0x60u, g.ld32(w + 0x6Cu) == x ? 1u : 0u);
        }
    }
    const uint32_t f = g.ld32(obj + 0x18u);
    setReg(ctx, 2, f);
    if (f != 0)
    {
        const uint32_t v = g.ld32(x + 0x68u);
        g.st32(obj + 0x64u, v);
        setReg(ctx, 2, v);
    }
    retVoid(ctx);
}
