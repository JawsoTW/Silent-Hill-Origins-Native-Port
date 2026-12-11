// 0x22A8D0 StringsEqualNoCase(a, b): compares two strings ignoring case (ASCII a-z folded to upper case, chars as
// signed bytes). Returns 1 when they are equal, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22A8D0, StringsEqualNoCase, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0), b = arg(ctx, 1);
    auto upper = [](int32_t c) { return static_cast<uint32_t>(c - 0x61) < 0x1A ? static_cast<int32_t>(static_cast<int8_t>(c - 0x20)) : c; };
    for (;;)
    {
        const int32_t ca = static_cast<int8_t>(g.ld8(a));
        if (ca == 0)
            break;
        const int32_t cb = static_cast<int8_t>(g.ld8(b));
        if (cb == 0)
            break;
        ++a;
        if (upper(ca) != upper(cb))
            return ret(ctx, 0);
        ++b;
    }
    ret(ctx, static_cast<int8_t>(g.ld8(a)) == static_cast<int8_t>(g.ld8(b)) ? 1 : 0);
}
