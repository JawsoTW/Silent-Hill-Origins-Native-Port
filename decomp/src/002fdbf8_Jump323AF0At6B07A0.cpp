// 0x2FDBF8 Jump323AF0At6B07A0 (x): j 0x323AF0(0x6B07A0, x)
#include "decomp_d.h"

PS2X_DECOMP(0x2FDBF8, Jump323AF0At6B07A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg64(ctx, 5, reg64(ctx, 4));
    setReg(ctx, 4, 0x6B07A0u);
    tailJump(ctx, 0x323AF0u);
}
