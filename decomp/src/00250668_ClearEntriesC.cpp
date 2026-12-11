// 0x250668 ClearEntriesC(obj): +0xC of each of the obj+4 16-byte entries at obj+0x10 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x250668, ClearEntriesC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(obj + 4)); ++i)
        g.st32(g.ld32(obj + 0x10) + (static_cast<uint32_t>(i) << 4) + 0xC, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
