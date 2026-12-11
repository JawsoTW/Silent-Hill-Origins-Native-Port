// 0x225B20 RwEngineClose() (RenderWare): closes the open device (0x225678 _rwDeviceSystemRequest(0x730FD8,
// rwDEVICESYSTEMCLOSE (1), NULL, NULL, 0)). When that worked: engine status (0x7310EC) = rwENGINESTATUSINITED (1) and
// the open count at gp-0x7C54 goes down by 1. Returns the request's result.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225B20, RwEngineClose, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const uint32_t device = 0x730FD8u;
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {device, 1, 0, 0});
    const uint64_t result = reg64(ctx, 2);
    if (result != 0)
    {
        const uint32_t openCount = g.ld32(reg(ctx, 28) - 0x7C54u);
        g.st32(device + 0x114, 1); // engineStatus
        g.st32(reg(ctx, 28) - 0x7C54u, openCount - 1);
    }
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
