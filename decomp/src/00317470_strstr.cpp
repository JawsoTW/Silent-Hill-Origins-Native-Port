// 0x317470 strstr (s, find): newlib strstr: the first place in s where the string find starts (s itself when find is empty), or 0
#include "decomp_d.h"

PS2X_DECOMP(0x317470, strstr, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    uint64_t s = reg64(ctx, 4);
    const uint32_t find = arg(ctx, 1);
    auto at = [&](uint32_t a) { return static_cast<int8_t>(g.ld8(a)); };
    if (at(static_cast<uint32_t>(s)) == 0)
    {
        setReg64(ctx, 2, at(find) == 0 ? s : 0);
        retVoid(ctx);
        return;
    }
    for (;;)
    {
        const int8_t first = at(find);
        if (first == 0)
            break;
        if (at(static_cast<uint32_t>(s)) == first)
        {
            uint32_t i = 1;
            while (at(find + i) != 0 && at(find + i) == at(static_cast<uint32_t>(s) + i))
                ++i;
            if (at(find + i) == 0)
                break;
        }
        s = sext(static_cast<uint32_t>(s) + 1);
        if (at(static_cast<uint32_t>(s)) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    setReg64(ctx, 2, s);
    retVoid(ctx);
}
