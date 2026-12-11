// 0x1DCF10 StartSlotMode4(obj, value): as 0x1DCE70 with mode 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCF10, StartSlotMode4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x48u, 0x1DCC80u);
    const uint32_t s = obj + g.ld32(0x33E664u);
    g.st32(s + 0x18u, arg(ctx, 1));
    g.st32(obj + g.ld32(0x33E664u) + 8u, 4);
    ret(ctx, s);
}
