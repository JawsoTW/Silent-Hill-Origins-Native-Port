// 0x25EC60 SetHighByte62(obj, b): the 16-bit value at +0x62 gets b as its high byte (low byte kept); returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25EC60, SetHighByte62, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t v = g.ld8(obj + 0x62) | ((arg(ctx, 1) & 0xFFu) << 8);
    g.st16(obj + 0x62, static_cast<uint16_t>(v));
    ret(ctx, v);
}
