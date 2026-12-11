// 0x2259E8 RwEngineStop() (RenderWare): tells the device (0x225678 _rwDeviceSystemRequest on the open device
// 0x730FD8) request 0x12 (finalize), runs the engine plugins' destructors on RwEngineInstance (0x24E5F8 with the
// engine registry 0x5C02E8), then request 3 (stop); when that worked, the engine status (+0x124) becomes 2
// (opened). Returns the request's result.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x2259E8, RwEngineStop, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t device = rw_engine::kGlobals + 0x10u;
    call(rdram, ctx, runtime, 0x225678u, {device, 0x12, 0, 0, 0});
    call(rdram, ctx, runtime, 0x24E5F8u, {0x5C02E8u, rw_engine::kGlobals});
    call(rdram, ctx, runtime, 0x225678u, {device, 3, 0, 0, 0});
    const uint64_t result = reg64(ctx, 2);
    setReg64(ctx, 3, result);
    if (result != 0)
        g.st32(rw_engine::kGlobals + 0x124u, 2);
    setReg64(ctx, 2, result);
    ctx->pc = reg(ctx, 31);
}
