// 0x2F67B0 ScaledCall2F7B00 (i, buf, count, n): with unit = the halfword at +0x2A of entry i (0x184 bytes each) of the table at 0x686340,
// returns 0x2F7B00(i, buf, count * unit, n * unit) (t0 = unit)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x2F67B0, ScaledCall2F7B00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0), buf = arg(ctx, 1), count = arg(ctx, 2), n = arg(ctx, 3);
    const uint32_t unit = g.ld16(0x686340u + i * 0x184u + 0x2A);
    setReg(ctx, 8, unit);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x2F7B00u, {i, buf, count * unit, unit * n})), retVoid(ctx));
}
