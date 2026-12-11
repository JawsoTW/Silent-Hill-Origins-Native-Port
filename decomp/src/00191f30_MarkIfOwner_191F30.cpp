// 0x191F30 MarkIfOwner_191F30(owner, obj): when obj is set: obj->+0x100 = 1 if obj->+0xF4 is owner, and
// returns 1; when obj is 0, v0 is left as it was
#include "ps2x_decomp.h"

PS2X_DECOMP(0x191F30, MarkIfOwner_191F30, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    if (reg64(ctx, 5) != 0)
    {
        const uint64_t current = static_cast<uint64_t>(sext(g.ld32(obj + 0xF4)));
        if (current == reg64(ctx, 4))
            g.st32(obj + 0x100, 1);
        setReg(ctx, 2, 1);
    }
    retVoid(ctx);
}
