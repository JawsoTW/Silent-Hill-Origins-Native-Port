// 0x1AB8E0 Return0_1AB8E0(): returns 0 (a virtual function, reached only through a vtable).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AB8E0, Return0_1AB8E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, 0u);
}
