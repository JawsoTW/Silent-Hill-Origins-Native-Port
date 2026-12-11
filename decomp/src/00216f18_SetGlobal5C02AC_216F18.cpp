// 0x216F18 SetGlobal5C02AC_216F18(value): the word at 0x5C02AC = value. (v0 keeps the upper half of that address, as
// the code leaves it.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x216F18, SetGlobal5C02AC_216F18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    g.st32(0x5C02ACu, value);
    ret(ctx, 0x5C0000u);
}
