// 0x1F3760 SetMode33EAEC(on): if on differs from the word at 0x33EAEC (whole register), stores it there and calls
// 0x217650(0, 1), 0x217650(1, 0) when on is non-zero, else 0x217650(0, 0), 0x217650(1, 1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F3760, SetMode33EAEC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cur = g.ld32(0x33EAECu);
    setReg(ctx, 2, cur);
    if (sext(cur) == reg64(ctx, 4))
        return retVoid(ctx);
    g.st32(0x33EAECu, arg(ctx, 0));
    if (reg64(ctx, 4) == 0)
    {
        call(rdram, ctx, runtime, 0x217650u, {0u, 0u});
        call(rdram, ctx, runtime, 0x217650u, {1u, 1u});
    }
    else
    {
        call(rdram, ctx, runtime, 0x217650u, {0u, 1u});
        call(rdram, ctx, runtime, 0x217650u, {1u, 0u});
    }
    retVoid(ctx);
}
