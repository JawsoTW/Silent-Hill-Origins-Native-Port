// 0x2255D8 EngineOpenDevice(device, openParams) (RenderWare, the device part of RwEngineOpen): through the device
// call 0x225678 registers the device (request 4 with the engine's device block 0x730FD8 and memoryFuncs 0x7310D0),
// opens it (request 0 with openParams; NULL fails: returns 0), then hands it the standard functions (request 0xB,
// stdFunc 0x731010, 0x1D of them). Counts the open in gp-0x7C54 and returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2255D8, EngineOpenDevice, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    constexpr uint32_t kDevice = 0x730FD8u, kMemoryFuncs = kDevice + 0xF8u, kStdFuncs = kDevice + 0x38u;
    const uint64_t device = reg64(ctx, 4), openParams = reg64(ctx, 5);
    call(rdram, ctx, runtime, 0x225678u, {static_cast<uint32_t>(device), 4u, kDevice, kMemoryFuncs, 0u});
    setReg64(ctx, 4, device);
    setReg64(ctx, 7, openParams);
    setReg64(ctx, 8, 0);
    call(rdram, ctx, runtime, 0x225678u, {static_cast<uint32_t>(device), 0u, 0u});
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    call(rdram, ctx, runtime, 0x225678u, {static_cast<uint32_t>(device), 0xBu, kStdFuncs, 0u, 0x1Du});
    const uint32_t openCount = reg(ctx, 28) - 0x7C54u;
    g.st32(openCount, g.ld32(openCount) + 1u);
    return ret(ctx, 1);
}
