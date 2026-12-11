// 0x2870B0 GetArrayEntry(object, index): the index-th word of the object's array (pointer at +0x0C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2870B0, GetArrayEntry_2870B0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t entry = (arg(ctx, 1) << 2) + g.ld32(arg(ctx, 0) + 0x0Cu);
    setReg(ctx, 5, entry);
    return ret(ctx, g.ld32(entry));
}
