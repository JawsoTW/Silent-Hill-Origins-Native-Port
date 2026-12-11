// 0x13B690 DoNothing_13B690(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B690, DoNothing_13B690, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
