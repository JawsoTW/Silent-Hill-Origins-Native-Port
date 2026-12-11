// 0x175FD8 DoNothing_175FD8(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x175FD8, DoNothing_175FD8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
