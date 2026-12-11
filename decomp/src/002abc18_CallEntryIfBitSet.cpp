// 0x2ABC18 CallEntryIfBitSet (obj, index): nothing when obj->+0x24 is 0; 12 when the bit numbered by the halfword obj->+0x20 is clear in the
// bit array obj->+0x24->+0x60; else 0x2AE128(entry->+4, entry->+8, obj, index) for the 12-byte entry index of obj->+0x10
#include "decomp_d.h"

PS2X_DECOMP(0x2ABC18, CallEntryIfBitSet, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 1) & 0xFFFFu;
    const uint32_t owner = g.ld32(obj + 0x24);
    if (owner == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t bit = g.ld16(obj + 0x20);
    const uint32_t words = g.ld32(owner + 0x60);
    if ((g.ld32(words + (bit >> 5) * 4) & (1u << (bit & 31))) == 0)
    {
        ret(ctx, 12);
        return;
    }
    const uint32_t entry = g.ld32(obj + 0x10) + index * 12;
    jal(rdram, ctx, runtime, 0x2AE128u, {g.ld32(entry + 4), g.ld32(entry + 8), obj, index});
    retVoid(ctx);
}
