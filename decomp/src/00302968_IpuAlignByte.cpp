// 0x302968 IpuAlignByte (dec): after 0x3027C8, skips (0x302800, a tail jump) the bits up to the next byte boundary of IPU_BP
#include "decomp_d.h"

PS2X_DECOMP(0x302968, IpuAlignByte, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t dec = arg(ctx, 0);
    uint32_t skip;
    {
        const Frame frame(ctx, 0x20);
        jal(rdram, ctx, runtime, 0x3027C8u);
        const uint32_t bp = g.ld32(0x10002020u);
        skip = (0u - (bp & 7)) & 7;
        setReg(ctx, 3, 0u - (bp & 7));
        setReg(ctx, 5, skip);
        setReg(ctx, 2, 0x10002020u);
    }
    if (skip != 0)
    {
        setReg(ctx, 4, dec);
        tailJump(ctx, 0x302800u);
        return;
    }
    retVoid(ctx);
}
