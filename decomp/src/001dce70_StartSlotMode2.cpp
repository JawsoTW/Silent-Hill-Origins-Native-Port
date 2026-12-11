// 0x1DCE70 StartSlotMode2(obj, value): obj+0x48 = 0x1DCC80 (a handler); s = obj + (word at 0x33E664): s+0x18 =
// value, then (offset read again) s+8 = 2. Returns the first s.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCE70, StartSlotMode2, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x48u, 0x1DCC80u);
    const uint32_t s = obj + g.ld32(0x33E664u);
    g.st32(s + 0x18u, arg(ctx, 1));
    g.st32(obj + g.ld32(0x33E664u) + 8u, 2);
    ret(ctx, s);
}
