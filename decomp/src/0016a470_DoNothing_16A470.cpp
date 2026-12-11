// 0x16A470 DoNothing_16A470(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x16A470, DoNothing_16A470, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
