// 0x20B7E8 ResetState1C4(obj): with s = word obj+0x1C4: s+0x24 = 0, s+0x2C = word obj+0x74 (left in v0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B7E8, ResetState1C4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1C4u);
    st32(rdram, state + 0x24u, 0);
    const uint32_t value = ld32(rdram, obj + 0x74u);
    st32(rdram, state + 0x2Cu, value);
    setReg(ctx, 3, state);
    ret(ctx, value);
}
