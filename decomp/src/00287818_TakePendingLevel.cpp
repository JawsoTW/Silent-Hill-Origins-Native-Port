// 0x287818 TakePendingLevel(): if the pending count at 0x7069C0 (0x7063B0 + 0x610) is positive, counts it down and
// clears 0x706AB4 and 0x706AA0; returns 1 then, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x287818, TakePendingLevel, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kBase = 0x7063B0u;
    const int32_t pending = static_cast<int32_t>(g.ld32(kBase + 0x610u));
    setReg(ctx, 3, kBase);
    if (pending <= 0)
    {
        setReg(ctx, 4, 0);
        return ret(ctx, 0);
    }
    g.st32(kBase + 0x704u, 0);
    g.st32(kBase + 0x610u, static_cast<uint32_t>(pending - 1));
    g.st32(kBase + 0x6F0u, 0);
    setReg(ctx, 4, 1);
    return ret(ctx, 1);
}
