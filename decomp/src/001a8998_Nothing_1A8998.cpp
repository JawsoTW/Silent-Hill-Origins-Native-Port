// 0x1A8998 Nothing_1A8998(): does nothing (an empty virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A8998, Nothing_1A8998, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
