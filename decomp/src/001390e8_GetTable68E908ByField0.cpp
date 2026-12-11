// 0x1390E8 GetTable68E908ByField0(obj): the word of the table at 0x68E908 picked by *obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1390E8, GetTable68E908ByField0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, g.ld32(0x68E908u + (g.ld32(obj) << 2)));
}
