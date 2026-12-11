// 0x1FF740 ClearFieldAtOffset_5C0144(obj): the word at obj + (offset held at 0x5C0144) = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF740, ClearFieldAtOffset_5C0144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t offset = ld32(rdram, 0x5C0144u);
    st32(rdram, obj + offset, 0);
    setReg(ctx, 3, offset);
    ret(ctx, obj);
}
