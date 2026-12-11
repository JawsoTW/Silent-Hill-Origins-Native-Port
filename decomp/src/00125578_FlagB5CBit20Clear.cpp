// 0x125578 FlagB5CBit20Clear(obj): 1 if bit 20 of obj+0xB5C is clear, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x125578, FlagB5CBit20Clear, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (static_cast<uint32_t>(static_cast<int32_t>(g.ld32(obj + 0xB5C)) >> 20) ^ 1) & 1);
}
