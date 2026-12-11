// 0x1DA130 Nop_1DA130(): does nothing (an empty function; the two instructions before it are dead).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA130, Nop_1DA130, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
