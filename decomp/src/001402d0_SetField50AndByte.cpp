// 0x1402D0 SetField50AndByte(obj, value): obj+0x50 = value; byte +2 of obj->+0x44 = the byte obj+0x4C, or 0 when
// value is 0 (whole register). Returns obj->+0x44.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1402D0, SetField50AndByte, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x50, arg(ctx, 1));
    const uint8_t b = reg64(ctx, 5) == 0 ? 0 : g.ld8(obj + 0x4C);
    const uint32_t p = g.ld32(obj + 0x44);
    g.st8(p + 2, b);
    ret(ctx, p);
}
