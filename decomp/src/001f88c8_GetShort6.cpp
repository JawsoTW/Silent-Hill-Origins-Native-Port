// 0x1F88C8 GetShort6(p): the signed 16-bit value at p+6.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F88C8, GetShort6, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    ret(ctx, static_cast<uint32_t>(static_cast<int16_t>(ld16(rdram, arg(ctx, 0) + 6u))));
}
