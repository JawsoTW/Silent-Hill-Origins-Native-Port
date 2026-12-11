// 0x168A90 SetFloat3386B0Fixed(f12): the float at 0x3386B0 = f12 and the word at 0x3386B4 = (int)(f12 * 1024) (the
// EE's truncating, saturating convert).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x168A90, SetFloat3386B0Fixed, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    g.stf(0x3386B0u, farg(ctx, 0));
    const float t1 = FPU_MUL_S(farg(ctx, 0), 1024.0f);
    const uint32_t t2 = static_cast<uint32_t>(cvtWS(t1));
    g.st32(0x3386B4u, t2);
    ctx->f[0] = t1;
    ret(ctx, 0x340000u);
}
