// 0x1255D0 GetOne_1255D0(): a method that answers 1.0 in f0 (funcs2 starts it 4 words early, dead tails).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1255D0, GetOne_1255D0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ctx->f[0] = 1.0f;
    setReg(ctx, 1, 0x3F800000u);
    retVoid(ctx);
}
