// 0x17E808 GetTable3388F0(value): the index-th word of the table at 0x3388F0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x17E808, GetTable3388F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(0x3388F0u + (value << 2)));
}
