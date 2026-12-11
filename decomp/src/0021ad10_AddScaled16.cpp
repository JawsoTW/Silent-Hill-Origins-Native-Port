// 0x21AD10 AddScaled16(value, value2): a + b * 16.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21AD10, AddScaled16, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const uint32_t value = arg(ctx, 0), value2 = arg(ctx, 1);
    ret(ctx, value + (value2 << 4));
}
