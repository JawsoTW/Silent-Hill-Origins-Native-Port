// 0x29B3C8 SyncWithStdio(on) (C++ library): ios::sync_with_stdio: sets the flag 0x681830 and points the four standard
// stream slots (0x6818C8, 0x681840, 0x681908, 0x681880) at either the stdio-synced buffers (on) or the plain ones;
// returns the old flag. Nothing changes when the flag already has that value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29B3C8, SyncWithStdio, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    constexpr uint32_t kFlag = 0x681830u;
    const uint32_t on = arg(ctx, 0);
    if (on == g.ld32(kFlag))
        return ret(ctx, on);
    uint32_t in, out, err;
    if (on != 0)
    {
        in = 0x682AF0u;
        out = 0x682B50u;
        err = 0x682BB0u;
    }
    else
    {
        in = 0x6829E8u;
        out = 0x682A40u;
        err = 0x682A98u;
    }
    setReg(ctx, 3, in);
    setReg(ctx, 4, out);
    g.st32(0x6818C8u, in);
    g.st32(0x681840u, out);
    g.st32(0x681908u, err);
    g.st32(0x681880u, err);
    const uint32_t old = g.ld32(kFlag);
    g.st32(kFlag, on);
    return ret(ctx, old);
}
