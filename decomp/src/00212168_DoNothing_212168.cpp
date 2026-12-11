// 0x212168 DoNothing_212168(): returns straight away.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212168, DoNothing_212168, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
