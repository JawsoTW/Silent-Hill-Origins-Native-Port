// 0x1DE700 SetFlag4Byte2(obj): for a non-null obj (whole register), byte obj+2 |= 4. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE700, SetFlag4Byte2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    if (obj != 0)
    {
        const uint32_t p = static_cast<uint32_t>(obj) + 2u;
        g.st8(p, static_cast<uint8_t>(g.ld8(p) | 4u));
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
