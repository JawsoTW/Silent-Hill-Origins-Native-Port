// 0x226498 RwFrameDestroyHierarchy(frame) (RenderWare): 0x226438 destroys the frame and all frames below it
// (children first). Returns TRUE (1).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x226498, RwFrameDestroyHierarchy, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    call(rdram, ctx, runtime, 0x226438u);
    ret(ctx, 1);
}
