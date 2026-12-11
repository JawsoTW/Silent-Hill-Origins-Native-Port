// 0x1FF758 CopyFieldAtOffset_5C0144(dst, src): with off = the word at 0x5C0144: word dst+off = word src+off;
// returns dst.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF758, CopyFieldAtOffset_5C0144, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t dst = arg(ctx, 0), src = arg(ctx, 1);
    const uint32_t offset = ld32(rdram, 0x5C0144u);
    const uint32_t value = ld32(rdram, src + offset);
    st32(rdram, dst + offset, value);
    setReg(ctx, 3, value);
    ret(ctx, dst);
}
