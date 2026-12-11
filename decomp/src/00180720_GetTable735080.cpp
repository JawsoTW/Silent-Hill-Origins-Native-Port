// 0x180720 GetTable735080(value): word value of the table at 0x735080.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x180720, GetTable735080, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 0);
    ret(ctx, g.ld32(0x735080u + (value << 2)));
}
