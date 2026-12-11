// 0x1FF7C0 SetFieldAtOffset_5C0144(obj, value): the word at obj + (offset held at 0x5C0144) = value. v0 is left
// holding 0x5C0000.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF7C0, SetFieldAtOffset_5C0144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t offset = ld32(rdram, 0x5C0144u);
    st32(rdram, arg(ctx, 0) + offset, arg(ctx, 1));
    setReg(ctx, 3, offset);
    ret(ctx, 0x5C0000u);
}
