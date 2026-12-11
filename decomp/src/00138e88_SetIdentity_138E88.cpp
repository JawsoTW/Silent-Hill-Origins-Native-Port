// 0x138E88 SetIdentity_138E88(unused, m): makes the 4x4 float matrix m the identity on its upper 3x4
// (1.0 on the diagonal at +0, +0x14, +0x28; 0 at +4, +8, +0x10, +0x18, +0x20, +0x24, +0x30, +0x34, +0x38) and sets
// bits
// 0x20003 in its flags word at +0xC
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138E88, SetIdentity_138E88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    const uint32_t one = 0x3F800000u; // 1.0f
    for (uint32_t at : {0x0u, 0x14u, 0x28u})
        g.st32(m + at, one);
    for (uint32_t at : {0x4u, 0x8u, 0x10u, 0x18u, 0x20u, 0x24u, 0x30u, 0x34u, 0x38u})
        g.st32(m + at, 0);
    const uint32_t flags = g.ld32(m + 0xC) | 0x20003u;
    g.st32(m + 0xC, flags);
    setReg(ctx, 2, 0x20003u);
    setReg(ctx, 3, flags);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    retVoid(ctx);
}
