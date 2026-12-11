// 0x151F80 StepParityC(obj, flags): obj+0xC - 1 with flags bit 0, + 1 with bit 1 (each stored), then obj+0xC = (it +
// 2) % 2 (signed). Returns whether flags has bit 5.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x151F80, StepParityC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    if (flags & 1)
        g.st32(obj + 0xC, g.ld32(obj + 0xC) - 1);
    if (flags & 2)
        g.st32(obj + 0xC, g.ld32(obj + 0xC) + 1);
    const int32_t v = static_cast<int32_t>(g.ld32(obj + 0xC) + 2);
    g.st32(obj + 0xC, static_cast<uint32_t>(v % 2));
    ret(ctx, (flags & 0x20) != 0 ? 1 : 0);
}
