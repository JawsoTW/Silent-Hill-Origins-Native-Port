// 0x10A3D8 FindByValue8(first, last, key): std::find over 8-byte entries in [first, last): the first whose +4 word
// equals key->+4. Returns it, or last.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10A3D8, FindByValue8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), last = arg(ctx, 1);
    const uint32_t want = g.ld32(arg(ctx, 2) + 4);
    uint32_t p = first;
    auto found = [&]()
    {
        if (p == first)
            setReg64(ctx, 2, reg64(ctx, 4)); // a0 untouched
        else
            setReg(ctx, 2, p);
        retVoid(ctx);
    };
    // the original is unrolled by 4: whole groups of 4 first, then the 0-3 left (any other count: none)
    for (int32_t groups = static_cast<int32_t>(last - first) >> 5; groups > 0; --groups)
        for (int i = 0; i < 4; ++i, p += 8)
            if (g.ld32(p + 4) == want)
                return found();
    const int32_t rest = static_cast<int32_t>(last - p) >> 3;
    if (rest >= 1 && rest <= 3)
        for (int32_t i = 0; i < rest; ++i, p += 8)
            if (g.ld32(p + 4) == want)
                return found();
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
