// 0x169938 DoNothing_169938(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x169938, DoNothing_169938, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
