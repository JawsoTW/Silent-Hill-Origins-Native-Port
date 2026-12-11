// 0x1A5920 SetFrameStepOne_1A5920(): SetFrameStep_1A58D8(1, 0xFFFF) and returns what that returns. (funcs2 starts it
// 4 words early, dead tails.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A5920, SetFrameStepOne_1A5920, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Frame frame(ctx, 0x10);
    call(rdram, ctx, runtime, 0x1A58D8u, {1u, 0xFFFFu});
    retVoid(ctx);
}
