// 0x23A9F8 ResetGsPacketHeads(): only when 0x6B3F20 is set (else returns 0). Takes the low 9 bits of four GS
// register shadows (0x735120, 0x735290, 0x7350D0, 0x7350F8), stores each << 11 into the second word of the
// packet heads 0x7355D0, 0x7355F0, 0x7355C0, 0x7355E0 and clears their first words; then gp-0x7B64 =
// 0x23A738(), gp-0x7B68 = 0x23A890(), runs 0x23A588 and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x23A9F8, ResetGsPacketHeads23A9F8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    if (g.ld32(0x6B3F20u) == 0)
        return ret(ctx, 0);
    const uint32_t a = (static_cast<uint32_t>(g.ld64(0x735120u)) & 0x1FFu) << 11;
    const uint32_t b = (static_cast<uint32_t>(g.ld64(0x735290u)) & 0x1FFu) << 11;
    const uint32_t c = (static_cast<uint32_t>(g.ld64(0x7350D0u)) & 0x1FFu) << 11;
    const uint32_t d = (static_cast<uint32_t>(g.ld64(0x7350F8u)) & 0x1FFu) << 11;
    g.st32(0x7355D4u, a);
    g.st32(0x7355F4u, b);
    g.st32(0x7355C4u, c);
    g.st32(0x7355E4u, d);
    g.st32(0x7355D0u, 0);
    g.st32(0x7355F0u, 0);
    g.st32(0x7355C0u, 0);
    g.st32(0x7355E0u, 0);
    // the scratch registers hold what the game left in them, in case a callee looks
    setReg(ctx, 3, c);
    setReg(ctx, 12, 0x730000u);
    setReg(ctx, 13, 0x730000u);
    const uint32_t gp = reg(ctx, 28);
    g.st32(gp - 0x7B64u, call(rdram, ctx, runtime, 0x23A738u,
                              {b, a, d, 0x7355F0u, 0x7355C0u, 0x7355E0u, 0x730000u, 0x730000u}));
    g.st32(gp - 0x7B68u, call(rdram, ctx, runtime, 0x23A890u));
    call(rdram, ctx, runtime, 0x23A588u);
    return ret(ctx, 1);
}
