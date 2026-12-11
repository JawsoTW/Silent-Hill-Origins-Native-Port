// 0x2F7B00 Jump2F7968Entry (i): j 0x2F7968 with v1 = i * 0x24, v0 = 0x7214C8 + that (entry i) and t0 = its +0x14
#include "decomp_d.h"

PS2X_DECOMP(0x2F7B00, Jump2F7968Entry, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t off = arg(ctx, 0) * 0x24u, e = 0x7214C8u + off;
    setReg(ctx, 3, off);
    setReg(ctx, 2, e);
    setReg(ctx, 8, g.ld32(e + 0x14));
    tailJump(ctx, 0x2F7968u);
}
