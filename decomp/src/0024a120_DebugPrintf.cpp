// 0x24A120 DebugPrintf(format, ...): the game's debug print, empty in the retail game (it only saves its arguments
// in its own stack frame, varargs style, and returns). Returns its first argument, as it leaves it in v0. 218 calls.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24A120, DebugPrintf, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, reg64(ctx, 4)); // v0 = a0, all 64 bits
    retVoid(ctx);
}
