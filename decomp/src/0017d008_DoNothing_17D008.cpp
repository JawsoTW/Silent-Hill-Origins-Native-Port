// 0x17D008 DoNothing_17D008(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17D008, DoNothing_17D008, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
