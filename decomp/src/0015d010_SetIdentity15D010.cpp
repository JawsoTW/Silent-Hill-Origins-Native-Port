// 0x15D010 SetIdentity15D010(unused, m): m (4x4 floats) = the identity, and the flags word at m->+0xC gets bits
// 0x20003
// (it is the 4th float of the first row); leaves 0x20003 in v0 and 0.0 in f0
#include "ps2x_decomp.h"

PS2X_DECOMP(0x15D010, SetIdentity15D010, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t m = arg(ctx, 1);
    const float one = 1.0f, zero = 0.0f;
    g.stf(m + 0x00, one);
    g.stf(m + 0x30, zero);
    g.st32(m + 0x0C, g.ld32(m + 0x0C) | 0x20003u);
    g.stf(m + 0x28, one);
    g.stf(m + 0x14, one);
    for (uint32_t off : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u})
        g.stf(m + off, zero);
    ctx->f[0] = zero;
    ret(ctx, 0x20003u);
}
