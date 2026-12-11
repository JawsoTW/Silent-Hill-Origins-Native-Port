// 0x1094B0 FindSpanAtLeast(first, last, want): std::find_if over 8-byte {begin, end} entries in [first, last): the
// first with end - begin >= want->+4 (unsigned). Returns it, or last.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1094B0, FindSpanAtLeast, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t first = arg(ctx, 0), last = arg(ctx, 1), want = arg(ctx, 2);
    uint32_t p = first;
    auto fits = [&]() { return !(g.ld32(p + 4) - g.ld32(p) < g.ld32(want + 4)); };
    auto found = [&]()
    {
        if (p == first)
            setReg64(ctx, 2, reg64(ctx, 4)); // a0 untouched
        else
            setReg(ctx, 2, p);
        retVoid(ctx);
    };
    // unrolled by 4 in the original: whole groups of 4 first, then the 0-3 left (any other count: none)
    for (int32_t groups = static_cast<int32_t>(last - first) >> 5; groups > 0; --groups)
        for (int i = 0; i < 4; ++i, p += 8)
            if (fits())
                return found();
    const int32_t rest = static_cast<int32_t>(last - p) >> 3;
    if (rest >= 1 && rest <= 3)
        for (int32_t i = 0; i < rest; ++i, p += 8)
            if (fits())
                return found();
    setReg64(ctx, 2, reg64(ctx, 5));
    retVoid(ctx);
}
