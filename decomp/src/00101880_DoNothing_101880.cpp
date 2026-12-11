// 0x101880 DoNothing_101880(): an empty method (pointers in the data at 0x1258CC and others; funcs2 starts its entry
// at 0x101828, dead tails).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101880, DoNothing_101880, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
