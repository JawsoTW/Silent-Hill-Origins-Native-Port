// 0x1AA7E0 ClearFieldC8_RetObj_1AA7E0(obj): obj+0xC8 = 0; returns obj (the same as 0x1AA380).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA7E0, ClearFieldC8_RetObj_1AA7E0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0xC8, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
