// 0x1D66F8 Entry38Plus18(i): &(table at word 0x6F8834)[i] + 0x18, entries 0x38 bytes.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D66F8, Entry38Plus18, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    ret(ctx, g.ld32(0x6F8834u) + i * 0x38u + 0x18u);
}
