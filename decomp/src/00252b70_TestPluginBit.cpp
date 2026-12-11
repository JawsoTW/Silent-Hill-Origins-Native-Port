// 0x252B70 TestPluginBit(obj): the bit numbered by obj's plugin word (at obj + the offset in 0x735620) in the bit
// array (+0xC) of the table at 0x735648; 1 or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x252B70, TestPluginBit, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBase = 0x735618u;
    const uint32_t table = g.ld32(kBase + 0x30u);
    const uint32_t at = arg(ctx, 0) + g.ld32(kBase + 8u);
    const int32_t bit = static_cast<int32_t>(g.ld32(at));
    const uint32_t byteAt = g.ld32(table + 0xCu) + static_cast<uint32_t>(bit >> 3);
    const uint32_t shift = static_cast<uint32_t>(bit) & 7u;
    setReg(ctx, 6, table);
    setReg(ctx, 4, at);
    setReg(ctx, 3, byteAt);
    setReg(ctx, 5, shift);
    return ret(ctx, (g.ld8(byteAt) >> shift) & 1u);
}
