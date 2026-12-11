// 0x138FD8 SetIdentityMatrix_138FD8(_, matrix): sets matrix to the identity and its flags +0xC |= 0x20003 (reached
// through pointers, the addiu at 0x139068 and others; funcs2 starts it 2 words early at 0x138FD0, a dead tail).
// Leaves 0x20003 in v0, 0 in f0 and 1 in f1 as the game does.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x138FD8, SetIdentityMatrix_138FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    ctx->f[1] = 1.0f;
    ctx->f[0] = 0.0f;
    const uint32_t flags = g.ld32(m + 0xC) | 0x20003u;
    g.stf(m, 1.0f);
    g.stf(m + 0x30, 0.0f);
    g.st32(m + 0xC, flags);
    setReg(ctx, 3, flags);
    g.stf(m + 0x28, 1.0f);
    g.stf(m + 0x14, 1.0f);
    for (uint32_t o : {0x10u, 0x8u, 0x4u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + o, 0.0f);
    ret(ctx, 0x20003u);
}
