// 0x2E9190 GetGlobal73A0 (): returns the word at gp-0x73A0
#include "decomp_d.h"

PS2X_DECOMP(0x2E9190, GetGlobal73A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    ret(ctx, g.ld32(reg(ctx, 28) - 0x73A0));
}
