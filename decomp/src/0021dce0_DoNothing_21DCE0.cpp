// 0x21DCE0 DoNothing_21DCE0(): returns straight away.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21DCE0, DoNothing_21DCE0, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
