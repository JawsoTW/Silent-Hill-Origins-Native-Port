// 0x323A58 FormatAndCount (a0, a1, &left, a3, ...): varargs wrapper: t0-t3 (64-bit) at +0x60 of a 0x80-byte frame, then
// n = 0x322C98(a0, a1, left, a3, t0 = frame + 0x60) and left -= n; returns n
#include "decomp_d.h"

PS2X_DECOMP(0x323A58, FormatAndCount, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    const uint32_t left = arg(ctx, 2);
    for (int i = 0; i < 4; ++i)
        g.st64(frame.at(0x60 + 8 * i), reg64(ctx, 8 + i));
    setReg(ctx, 8, frame.at(0x60));
    const uint32_t n = jal(rdram, ctx, runtime, 0x322C98u, {arg(ctx, 0), arg(ctx, 1), g.ld32(left)});
    g.st32(left, g.ld32(left) - n);
    retVoid(ctx);
}
