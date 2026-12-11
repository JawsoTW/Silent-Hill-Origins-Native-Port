// 0x3027C8 IpuSyncIfBusy2 (): when IPU_CTRL (0x10002010) is busy (bit 31) without an end-of-code (bit 14), a tail jump to 0x3001A0
#include "decomp_d.h"

PS2X_DECOMP(0x3027C8, IpuSyncIfBusy2, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ctrl = g.ld32(0x10002010u);
    setReg(ctx, 5, 0x80004000u);
    setReg(ctx, 3, ctrl & 0x80004000u);
    setReg(ctx, 2, 0x80000000u);
    if ((ctrl & 0x80004000u) == 0x80000000u)
    {
        tailJump(ctx, 0x3001A0u);
        return;
    }
    retVoid(ctx);
}
