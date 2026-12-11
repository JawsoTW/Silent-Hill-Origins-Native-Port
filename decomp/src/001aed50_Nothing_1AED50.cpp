// 0x1AED50 Nothing_1AED50(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AED50, Nothing_1AED50, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
