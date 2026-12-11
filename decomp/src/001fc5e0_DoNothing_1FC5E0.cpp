// 0x1FC5E0 DoNothing_1FC5E0(): returns straight away.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FC5E0, DoNothing_1FC5E0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
