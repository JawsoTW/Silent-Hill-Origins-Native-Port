// 0x125410 SquareFloatE24(obj): the float obj+0xE24 squared (f0).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x125410, SquareFloatE24, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float t1 = FPU_MUL_S(g.ldf(obj + 0xE24), g.ldf(obj + 0xE24));
    ctx->f[0] = t1;
    retVoid(ctx);
}
