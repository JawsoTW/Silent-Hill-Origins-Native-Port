// 0x1C6398 CanStart_1C6398(obj, kind, flag): whether kind is allowed now (a jump table at 0x69ED60): 0, 1 -> yes;
// 2 -> unless obj+0x28C is set; 3 -> unless obj+0x2D0 is set; 4 -> unless obj+0x314 or obj+0x28C is set; 5 and up
// -> no. When not allowed: obj+0x3C8 = 1 and obj+0x3E4 = 1 if flag is 0, else 0. Returns 1 when allowed, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6398, CanStart_1C6398, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kTable = 0x69ED60u;
    const uint32_t obj = arg(ctx, 0);
    const uint64_t kind = reg64(ctx, 5);
    bool allowed = false;
    if (kind < 5)
    {
        setReg(ctx, 4, g.ld32(kTable + static_cast<uint32_t>(kind) * 4u));
        switch (kind)
        {
        case 0:
        case 1:
            allowed = true;
            break;
        case 2:
            allowed = g.ld32(obj + 0x28Cu) == 0;
            break;
        case 3:
            allowed = g.ld32(obj + 0x2D0u) == 0;
            break;
        default:
            allowed = g.ld32(obj + 0x314u) == 0 && g.ld32(obj + 0x28Cu) == 0;
            break;
        }
    }
    if (allowed)
    {
        ret(ctx, 1);
        return;
    }
    g.st32(obj + 0x3C8u, 1);
    g.st32(obj + 0x3E4u, reg64(ctx, 6) == 0 ? 1u : 0u);
    ret(ctx, 0);
}
