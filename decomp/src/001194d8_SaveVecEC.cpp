// 0x1194D8 SaveVecEC(obj): when obj+0x280 is set, copies the 12 bytes at obj+0xEC to obj+0x274 and sets +0x284 = 1,
// +0x288 = 0. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1194D8, SaveVecEC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x280) != 0)
    {
        const uint64_t v = g.ldu64(obj + 0xEC);
        const uint32_t w = g.ld32(obj + 0xF4);
        g.stu64(obj + 0x274, v);
        g.st32(obj + 0x27C, w);
        g.st32(obj + 0x284, 1);
        g.st32(obj + 0x288, 0);
    }
    ret(ctx, 1);
}
