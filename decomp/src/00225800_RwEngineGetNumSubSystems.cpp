// 0x225800 RwEngineGetNumSubSystems() (RenderWare): numSubSystems = 1 (a word on the stack, 0x20-byte frame), then
// 0x225678 _rwDeviceSystemRequest(0x730FD8, rwDEVICESYSTEMGETNUMSUBSYSTEMS (13), &numSubSystems, NULL, 0).
// Returns numSubSystems (whatever the request did).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225800, RwEngineGetNumSubSystems, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame frame(ctx, 0x20);
    const uint32_t numSubSystems = frame.at(0);
    g.st32(numSubSystems, 1);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 13, numSubSystems, 0});
    ret(ctx, g.ld32(numSubSystems));
}
