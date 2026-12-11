// 0x1D65D8 Field28Address_1D65D8(obj): returns the address obj + 0x28.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D65D8, Field28Address_1D65D8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    (void)rdram;
    (void)runtime;
    ret(ctx, arg(ctx, 0) + 0x28u);
}
