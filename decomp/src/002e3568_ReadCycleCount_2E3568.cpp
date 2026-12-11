// 0x2E3568 ReadCycleCount_2E3568(): returns the COP0 Count register (the CPU cycle counter), sign-extended.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E3568, ReadCycleCount_2E3568, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    setReg64(ctx, 2, sext(ctx->cop0_count)); // mfc0 v0, Count
    retVoid(ctx);
}
