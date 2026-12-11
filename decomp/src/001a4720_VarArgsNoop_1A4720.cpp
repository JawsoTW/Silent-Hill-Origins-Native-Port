// 0x1A4720 VarArgsNoop_1A4720(...): a variadic function whose body is empty: it only spills a1-t3 (+0x48..) and
// f12/f14/f16/f18 (+0x38..) into its 0x80-byte frame, as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A4720, VarArgsNoop_1A4720, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x80);
    for (int r = 5; r <= 11; ++r)
        g.st64(f.at(0x48u + static_cast<uint32_t>(r - 5) * 8u), reg64(ctx, r));
    g.stf(f.at(0x38), ctx->f[12]);
    g.stf(f.at(0x3C), ctx->f[14]);
    g.stf(f.at(0x40), ctx->f[16]);
    g.stf(f.at(0x44), ctx->f[18]);
    retVoid(ctx);
}
