// 0x146A70 DoNothing_146A70(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x146A70, DoNothing_146A70, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
