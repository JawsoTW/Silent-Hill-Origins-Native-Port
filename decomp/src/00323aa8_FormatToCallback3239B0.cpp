// 0x323AA8 FormatToCallback3239B0 (a0, fmt, a2, ...): varargs wrapper: puts a0 at the bottom of a 0x90-byte stack frame and a3, t0-t3
// (64-bit) at +0x68, then 0x322C98(0x3239B0, frame, fmt, a2, t0 = frame + 0x68); returns its v0
#include "decomp_d.h"

PS2X_DECOMP(0x323AA8, FormatToCallback3239B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t first = arg(ctx, 0), fmt = arg(ctx, 1), a2 = arg(ctx, 2);
    g.st64(frame.at(0x68), reg64(ctx, 7));
    g.st32(frame.at(0), first);
    for (int i = 0; i < 4; ++i)
        g.st64(frame.at(0x70 + 8 * i), reg64(ctx, 8 + i));
    setReg(ctx, 8, frame.at(0x68));
    jal(rdram, ctx, runtime, 0x322C98u, {0x3239B0u, frame.at(0), fmt, a2});
    retVoid(ctx);
}
