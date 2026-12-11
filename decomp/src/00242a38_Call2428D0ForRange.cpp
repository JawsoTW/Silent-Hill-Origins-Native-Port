// 0x242A38 Call2428D0ForRange(base, unused, first, last): 0x2428D0(0x6AB5A0 when bit 0 of the byte at gp - 0x7B20
// is set, else 0x6AB590, 0, base + first * 64, base + last * 64); returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x242A38, Call2428D0ForRange, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint32_t base = arg(ctx, 0);
    const bool alt = (g.ld8(reg(ctx, 28) - 0x7B20u) & 1u) != 0;
    setReg64(ctx, 3, reg64(ctx, 4));
    setReg(ctx, 2, 0x6B0000u);
    call(rdram, ctx, runtime, 0x2428D0u,
         {alt ? 0x6AB5A0u : 0x6AB590u, 0, base + (arg(ctx, 2) << 6), base + (arg(ctx, 3) << 6)});
    return ret(ctx, 1);
}
