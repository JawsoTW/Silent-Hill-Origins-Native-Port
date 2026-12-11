// 0x1A70F0 InitHandle(obj): obj+0 = 0, +0x20 (16-bit) = 0xFFFF, +4 = 0, +8 = 0; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A70F0, InitHandle, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st16(obj + 0x20, 0xFFFFu);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
