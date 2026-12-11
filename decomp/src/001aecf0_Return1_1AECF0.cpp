// 0x1AECF0 Return1_1AECF0(): returns 1 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AECF0, Return1_1AECF0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 1u);
}
