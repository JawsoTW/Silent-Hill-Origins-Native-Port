// 0x1AED00 Nothing_1AED00(): does nothing (an empty virtual function, reached only through a vtable). (funcs2 starts it 2 words early, a dead tail.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AED00, Nothing_1AED00, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    retVoid(ctx);
}
