// 0x208300 SetHandler2081E0(obj): the word at (word obj+0x1B4) = 0x2081E0 (also left in v0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x208300, SetHandler2081E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t target = ld32(rdram, arg(ctx, 0) + 0x1B4u);
    st32(rdram, target, 0x2081E0u);
    setReg(ctx, 3, target);
    ret(ctx, 0x2081E0u);
}
