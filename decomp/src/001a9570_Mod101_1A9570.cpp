// 0x1A9570 Mod101_1A9570(a0, n): n % 101 (unsigned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A9570, Mod101_1A9570, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg(ctx, 3, 0x65);
    ret(ctx, arg(ctx, 1) % 101u);
}
