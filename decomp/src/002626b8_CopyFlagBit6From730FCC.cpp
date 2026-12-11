// 0x2626B8 CopyFlagBit6From730FCC(obj): p+0x2A (byte) = bit 6 of word +8 of what 0x730FCC points to (v0 keeps the
// upper half of the address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2626B8, CopyFlagBit6From730FCC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(0x730FCCu);
    const uint32_t t2 = (g.ld32(t1 + 8) >> 6) & 1;
    g.st8(obj + 0x2A, static_cast<uint8_t>(t2));
    ret(ctx, 0x730000u);
}
