// 0x2AD0B8 SetBit(obj, item, on): sets (on != 0) or clears bit number item->+0x20 (16-bit) in the bit array at
// obj->+0x5C. Returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2AD0B8, SetBit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), item = arg(ctx, 1);
    const uint32_t idx = g.ld16(item + 0x20);
    const uint32_t word = g.ld32(obj + 0x5C) + (idx >> 5) * 4;
    const uint32_t bit = 1u << (idx & 31);
    const uint32_t v = g.ld32(word);
    g.st32(word, arg(ctx, 2) ? v | bit : v & ~bit);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
