// 0x2F6E00 ScaleCall2F6DB8 (i, x): e = 0x686340 + i * 0x184 (16-bit fields +0x2A mul, +0x2C div): returns
// 0x2F6DB8(i, x * mul / div, mul) (signed divide; by 0: the game's break 7 and the EE's result)
#include "decomp_d.h"

PS2X_DECOMP(0x2F6E00, ScaleCall2F6DB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0), x = arg(ctx, 1);
    const uint32_t e = i * 0x184u + 0x686340u;
    const uint32_t mul = g.ld16(e + 0x2A), div = g.ld16(e + 0x2C);
    const uint32_t prod = x * mul;
    if (div == 0)
        divZeroBreak(rdram, ctx, runtime);
    const uint32_t q = divLo(ctx, prod, div);
    jal(rdram, ctx, runtime, 0x2F6DB8u, {i, q, mul});
    retVoid(ctx);
}
