// 0x1DCE38 SetHandler48To1DCC80(obj): obj+0x48 = 0x1DCC80 (a game function), and +8 of the entry at obj + the offset
// held at 0x33E664 = 1 (v0 keeps the upper half of that address).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DCE38, SetHandler48To1DCC80, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x48, 0x1DCC80u); // (the code then tests that address for 0 and would store 0x2544B8: it never is)
    g.st32(obj + g.ld32(0x33E664u) + 8, 1);
    ret(ctx, 0x340000u);
}
