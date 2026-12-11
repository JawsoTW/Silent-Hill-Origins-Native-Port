// 0x225890 RwEngineSetSubSystem(index) (RenderWare): asks the open device (0x730FD8, in RwEngineInstance) with
// 0x225678 _rwDeviceSystemRequest(device, rwDEVICESYSTEMSETSUBSYSTEM (16), NULL, NULL, index). Returns whether it
// worked (1 / 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225890, RwEngineSetSubSystem, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x10); // the game's stack frame: callees see the same stack addresses
    const uint64_t index = reg64(ctx, 4);
    setReg64(ctx, 8, index);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 16, 0, 0});
    ret(ctx, reg64(ctx, 2) != 0 ? 1 : 0);
}
