// 0x21B420 InitCounter34(obj): obj {+0 1, +4 .. +0x30 all 0}; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B420, InitCounter34, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    st32(rdram, obj + 4u, 0);
    st32(rdram, obj, 1);
    for (uint32_t off = 8; off <= 0x30u; off += 4)
        st32(rdram, obj + off, 0);
    ret(ctx, obj);
}
