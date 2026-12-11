// 0x175FE0 DoNothing_175FE0(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x175FE0, DoNothing_175FE0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
