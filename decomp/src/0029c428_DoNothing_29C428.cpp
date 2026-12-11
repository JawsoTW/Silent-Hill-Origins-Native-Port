// 0x29C428 DoNothing(): an empty function (a C++ library virtual that does nothing).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C428, DoNothing_29C428, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    return retVoid(ctx);
}
