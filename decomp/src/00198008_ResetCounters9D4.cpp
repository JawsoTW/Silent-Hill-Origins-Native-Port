// 0x198008 ResetCounters9D4(obj): zeroes obj+0x9DC, +0xC (byte), +8, +0x9D4, +0x9D8.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x198008, ResetCounters9D4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x9DC, 0);
    g.st8(obj + 0xC, 0);
    g.st32(obj + 8, 0);
    g.st32(obj + 0x9D4, 0);
    g.st32(obj + 0x9D8, 0);
    retVoid(ctx);
}
