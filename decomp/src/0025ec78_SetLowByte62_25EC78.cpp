// 0x25EC78 SetLowByte62_25EC78(obj, value): the halfword at obj+0x62 keeps its high byte and takes value's low
// byte as its low byte. Returns the new halfword.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EC78, SetLowByte62_25EC78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t o = arg(ctx, 0);
    const uint32_t h = (g.ld16(o + 0x62u) & 0xFF00u) | (reg(ctx, 5) & 0xFFu);
    g.st16(o + 0x62u, static_cast<uint16_t>(h));
    return ret(ctx, h);
}
