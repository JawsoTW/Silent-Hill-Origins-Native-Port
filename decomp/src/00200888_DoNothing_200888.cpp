// 0x200888 DoNothing_200888(): returns straight away.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x200888, DoNothing_200888, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    ps2x_decomp::retVoid(ctx);
}
