// 0x2258C8 RwEngineGetNumVideoModes() (RenderWare): 0x225678 _rwDeviceSystemRequest(0x730FD8,
// rwDEVICESYSTEMGETNUMMODES (5), &numModes, NULL, 0), numModes a stack word (0x20-byte frame, not set first).
// Returns numModes when the request worked, else -1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2258C8, RwEngineGetNumVideoModes, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t numModes = frame.at(0);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 5, numModes, 0});
    ret(ctx, reg64(ctx, 2) != 0 ? g.ld32(numModes) : 0xFFFFFFFFu);
}
