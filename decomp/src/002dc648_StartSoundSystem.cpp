// 0x2DC648 StartSoundSystem (): 0x2DB068(0x684370, 3), 0x2E3FA0(0x684368, 1) and RunAllUntilFail (0x2DE2E0)(0x684380, 1) must each return 1;
// returns 1 when all do, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2DC648, StartSoundSystem, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2DB068u, {0x684370u, 3u});
    if (reg64(ctx, 2) != 1)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2E3FA0u, {0x684368u, 1u});
    if (reg64(ctx, 2) != 1)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x2DE2E0u, {0x684380u, 1u});
    ret(ctx, reg64(ctx, 2) == 1 ? 1u : 0u);
}
