// 0x265008 SetPipelineFromId7C(object, offset, size, id) (RenderWare plugin constructor): stores the pipeline for id
// (0x265168) at object+0x7C and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x265008, SetPipelineFromId7C, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0);
    setReg64(ctx, 4, reg64(ctx, 7));
    call(rdram, ctx, runtime, 0x265168u);
    g.st32(object + 0x7Cu, reg(ctx, 2));
    return ret(ctx, 1);
}
