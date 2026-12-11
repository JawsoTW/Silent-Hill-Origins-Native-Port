// 0x225950 RwEngineGetCurrentVideoMode() (RenderWare): 0x225678 _rwDeviceSystemRequest(0x730FD8,
// rwDEVICESYSTEMGETMODE (10), &mode, NULL, 0), mode a stack word (0x20-byte frame, not set first). Returns mode when
// the request worked, else -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225950, RwEngineGetCurrentVideoMode, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t mode = frame.at(0);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 10, mode, 0});
    ret(ctx, reg64(ctx, 2) != 0 ? g.ld32(mode) : 0xFFFFFFFFu);
}
