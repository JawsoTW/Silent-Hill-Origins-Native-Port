// 0x25B3B0 GetWorldPluginSizes(first, second): stores the words at 0x5C1278 and 0x5C127C through the pointers that
// are not NULL. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25B3B0, GetWorldPluginSizes, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t first = reg64(ctx, 4), second = reg64(ctx, 5);
    setReg(ctx, 2, 0x5C0000u);
    if (first != 0)
    {
        setReg(ctx, 3, g.ld32(0x5C1278u));
        g.st32(static_cast<uint32_t>(first), g.ld32(0x5C1278u));
    }
    if (second != 0)
    {
        setReg(ctx, 3, g.ld32(0x5C127Cu));
        g.st32(static_cast<uint32_t>(second), g.ld32(0x5C127Cu));
    }
    return ret(ctx, 1);
}
