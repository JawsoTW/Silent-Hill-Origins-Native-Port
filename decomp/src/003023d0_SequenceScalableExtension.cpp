// 0x3023D0 SequenceScalableExtension (dec): the error "_sequenceScalableExtension() is not implemented" (0x2FDD70, a tail jump)
#include "decomp_d.h"

PS2X_DECOMP(0x3023D0, SequenceScalableExtension, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    setReg(ctx, 5, 0x6B0A20u);
    tailJump(ctx, 0x2FDD70u);
}
