// 0x1A5398 Clear24_RetObj(obj): zeroes 6 words (+0 to +0x14); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5398, Clear24_RetObj, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj, 0);
    g.st32(obj + 4, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0xC, 0);
    g.st32(obj + 0x14, 0);
    g.st32(obj + 0x10, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
