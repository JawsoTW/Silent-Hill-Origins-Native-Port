// 0x20D678 StoreThirdInFourth(a, b, value, out): *out = value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D678, StoreThirdInFourth, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 3), arg(ctx, 2));
    retVoid(ctx);
}
