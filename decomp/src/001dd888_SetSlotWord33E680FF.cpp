// 0x1DD888 SetSlotWord33E680FF(obj): if the offset at 0x33E680 is > 0, the word at obj + offset = 0xFF. Returns obj
// (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD888, SetSlotWord33E680FF, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const int32_t offset = static_cast<int32_t>(g.ld32(0x33E680u));
    if (offset > 0)
        g.st32(obj + static_cast<uint32_t>(offset), 0xFFu);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
