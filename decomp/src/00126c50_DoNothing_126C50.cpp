// 0x126C50 DoNothing_126C50(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x126C50, DoNothing_126C50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
