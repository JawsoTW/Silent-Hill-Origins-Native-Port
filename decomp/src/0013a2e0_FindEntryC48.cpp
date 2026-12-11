// 0x13A2E0 FindEntryC48(obj, key): the first 12-byte entry from obj+0x48 (obj+0x44 of them, signed) whose +0 is key
// (whole register compared), or 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13A2E0, FindEntryC48, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(g.ld32(obj + 0x44));
    uint32_t e = obj + 0x48;
    for (int32_t i = 0; i < n; ++i, e += 0xC)
        if (sext(g.ld32(e)) == reg64(ctx, 5))
            return ret(ctx, e);
    ret(ctx, 0);
}
