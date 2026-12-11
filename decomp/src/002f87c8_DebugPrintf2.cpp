// 0x2F87C8 DebugPrintf2(format, ...): another empty debug print (it only saves its arguments in its own stack frame).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2F87C8, DebugPrintf2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
