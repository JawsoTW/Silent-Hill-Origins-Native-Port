// 0x210638 DoNothing_210638(): returns straight away.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x210638, DoNothing_210638, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
