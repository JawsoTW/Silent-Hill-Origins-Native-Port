// 0x107A50 DoNothing_107A50(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107A50, DoNothing_107A50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
