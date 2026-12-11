// 0x1A89A0 Return3_1A89A0(): returns 3 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A89A0, Return3_1A89A0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 3u);
}
