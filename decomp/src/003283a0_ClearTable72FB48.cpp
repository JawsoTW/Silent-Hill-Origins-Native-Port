// 0x3283A0 ClearTable72FB48 (): clears the words at 0x6885B0 and 0x6885B4, then memset(0x72FB48, 0, 0x200) as a tail call (0x3124F4)
#include "decomp_d.h"

PS2X_DECOMP(0x3283A0, ClearTable72FB48, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6885B0u, 0);
    g.st32(0x6885B4u, 0);
    setReg(ctx, 4, 0x72FB48u);
    setReg(ctx, 5, 0);
    setReg(ctx, 6, 0x200);
    tailJump(ctx, 0x3124F4u);
}
