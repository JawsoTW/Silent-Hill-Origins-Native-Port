// 0x1AECE8 Nothing_1AECE8(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AECE8, Nothing_1AECE8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
