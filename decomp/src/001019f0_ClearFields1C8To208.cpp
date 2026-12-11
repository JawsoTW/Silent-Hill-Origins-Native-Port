// 0x1019F0 ClearFields1C8To208(obj): clears obj+0x1C8, +0x1F0..+0x1F8 and +0x200..+0x208; returns obj+0x1F0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1019F0, ClearFields1C8To208, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x1C8, 0);
    g.st32(obj + 0x1F4, 0);
    g.st32(obj + 0x1F8, 0);
    g.st32(obj + 0x1F0, 0);
    g.st32(obj + 0x204, 0);
    g.st32(obj + 0x208, 0);
    g.st32(obj + 0x200, 0);
    ret(ctx, obj + 0x1F0);
}
