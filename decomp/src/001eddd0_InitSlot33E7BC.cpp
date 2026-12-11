// 0x1EDDD0 InitSlot33E7BC(obj): with offset = the word at 0x33E7BC (read again before each store): obj+offset = -1,
// obj+offset+4 = 0, obj+offset+8 = 0. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1EDDD0, InitSlot33E7BC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + g.ld32(0x33E7BCu), 0xFFFFFFFFu);
    g.st32(obj + g.ld32(0x33E7BCu) + 4u, 0);
    g.st32(obj + g.ld32(0x33E7BCu) + 8u, 0);
    setReg64(ctx, 2, reg64(ctx, 4));
    retVoid(ctx);
}
