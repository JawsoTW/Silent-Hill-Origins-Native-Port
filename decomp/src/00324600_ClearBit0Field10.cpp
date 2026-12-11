// 0x324600 ClearBit0Field10(obj): +0x18 = 0 and bit 0 of +0x10 cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x324600, ClearBit0Field10, ps2x_decomp::Leaf | ps2x_decomp::Void)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x18, 0);
    g.st32(obj + 0x10, g.ld32(obj + 0x10) & ~1u);
    retVoid(ctx);
}
