// 0x1CAA60 InitTransform_1CAA60(m): sets the 4x4 float matrix at m to the identity (1.0 on the diagonal at +0, +0x14,
// +0x28; +0x3C is not touched) with the other words of the first 15 cleared except the flags word +0xC, which gets
// bits 0x20003 set. f0 = 0.0, f1 = 1.0 and v0 = 0x20003 are left as the game leaves them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CAA60, InitTransform_1CAA60, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 0);
    constexpr uint32_t kOne = 0x3F800000u; // 1.0f
    g.st32(m + 0x0u, kOne);
    g.st32(m + 0x30u, 0);
    g.st32(m + 0xCu, g.ld32(m + 0xCu) | 0x20003u);
    g.st32(m + 0x28u, kOne);
    g.st32(m + 0x14u, kOne);
    for (uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.st32(m + o, 0);
    ctx->f[0] = 0.0f;
    ctx->f[1] = 1.0f;
    setReg(ctx, 3, g.ld32(m + 0xCu));
    ret(ctx, 0x20003u);
}
