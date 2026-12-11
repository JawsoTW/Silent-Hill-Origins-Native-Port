// 0x1F0B88 Nop_1F0B88(): does nothing (an empty function).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F0B88, Nop_1F0B88, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
