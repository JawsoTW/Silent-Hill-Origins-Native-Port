// 0x1DA0B0 Return809_1DA0B0(): returns 0x809 (a vtable stub).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DA0B0, Return809_1DA0B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, 0x809u);
}
