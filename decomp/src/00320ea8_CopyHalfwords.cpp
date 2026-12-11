// 0x320EA8 CopyHalfwords (dst, src, count): copies count 16-bit words (0x1D7F70 with count * 2 bytes); returns dst
#include "decomp_d.h"

PS2X_DECOMP(0x320EA8, CopyHalfwords, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint64_t dst = reg64(ctx, 4);
    const Frame frame(ctx, 0x20);
    setReg(ctx, 6, arg(ctx, 2) << 1);
    jal(rdram, ctx, runtime, 0x1D7F70u);
    setReg64(ctx, 2, dst);
    retVoid(ctx);
}
