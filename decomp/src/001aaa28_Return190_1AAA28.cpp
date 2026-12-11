// 0x1AAA28 Return190_1AAA28(): returns 0x190 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AAA28, Return190_1AAA28, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0x190u);
}
