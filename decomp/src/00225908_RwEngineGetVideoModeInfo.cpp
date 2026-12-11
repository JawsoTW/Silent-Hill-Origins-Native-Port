// 0x225908 RwEngineGetVideoModeInfo(modeInfo, modeIndex) (RenderWare): fills *modeInfo for video mode modeIndex with
// 0x225678 _rwDeviceSystemRequest(0x730FD8, rwDEVICESYSTEMGETMODEINFO (6), modeInfo, NULL, modeIndex). Returns
// modeInfo (whole register) when that worked, else NULL.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225908, RwEngineGetVideoModeInfo, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t modeInfo = reg64(ctx, 4), modeIndex = reg64(ctx, 5);
    setReg64(ctx, 8, modeIndex);
    setReg64(ctx, 6, modeInfo);
    setReg64(ctx, 7, 0);
    call(rdram, ctx, runtime, 0x225678u, {0x730FD8u, 6});
    setReg64(ctx, 2, reg64(ctx, 2) != 0 ? modeInfo : 0);
    retVoid(ctx);
}
