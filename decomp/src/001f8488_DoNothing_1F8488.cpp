// 0x1F8488 DoNothing_1F8488(): returns straight away.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8488, DoNothing_1F8488, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
