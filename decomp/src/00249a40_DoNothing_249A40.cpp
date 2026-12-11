// 0x249A40 DoNothing_249A40(): does nothing (an empty stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x249A40, DoNothing_249A40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
