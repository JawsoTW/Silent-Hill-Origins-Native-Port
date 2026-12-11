// 0x302F00 IpuSyncMode (mode): 0 waits until the IPU is not busy (IPU_CTRL bit 31) and returns 0; 1 returns the busy bit; any
// other mode 0
#include "decomp_d.h"

PS2X_DECOMP(0x302F00, IpuSyncMode, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t mode = reg64(ctx, 4);
    uint32_t result = 0;
    if (mode == 0)
    {
        setReg(ctx, 3, 0x10002010u);
        while (static_cast<int32_t>(g.ld32(0x10002010u)) < 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
    }
    else if (mode == 1)
        result = g.ld32(0x10002010u) >> 31;
    setReg(ctx, 3, result);
    ret(ctx, result);
}
