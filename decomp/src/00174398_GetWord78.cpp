// 0x174398 GetWord78(value, value2): word value2 of the array at value+0x78.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x174398, GetWord78, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, g.ld32(value + (value2 << 2) + 0x78));
}
