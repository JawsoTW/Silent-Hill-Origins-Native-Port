// 0x307310 DoNothing307310 (): an empty function: returns at once, v0 untouched
#include "decomp_d.h"

PS2X_DECOMP(0x307310, DoNothing307310, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    retVoid(ctx);
}
