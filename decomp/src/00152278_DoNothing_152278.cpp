// 0x152278 DoNothing_152278(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x152278, DoNothing_152278, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
