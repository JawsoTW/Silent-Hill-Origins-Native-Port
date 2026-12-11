// 0x313C28 Printf (fmt, ...): newlib printf: the register arguments go to a 0x90-byte stack frame (a1-t3 64-bit at +0x58,
// f12 f14 f16 f18 at +0x48), stdout's reent is set, then returns 0x317F90(stdout, fmt, the list) (vfprintf)
#include "decomp_d.h"

PS2X_DECOMP(0x313C28, Printf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x90);
    const uint32_t fmt = arg(ctx, 0);
    for (int i = 0; i < 7; ++i)
        g.st64(frame.at(0x58 + 8 * i), reg64(ctx, 5 + i));
    for (int i = 0; i < 4; ++i)
        g.stf(frame.at(0x48 + 4 * i), ctx->f[12 + 2 * i]);
    const uint32_t reent = g.ld32(0x686CCCu);
    g.st32(g.ld32(reent + 8) + 0x54, reent);
    const uint32_t out = g.ld32(g.ld32(0x686CCCu) + 8);
    jal(rdram, ctx, runtime, 0x317F90u, {out, fmt, frame.at(0x58)});
    retVoid(ctx);
}
