// 0x24CA90 MemoryModuleOpen(memoryFuncs) (RenderWare, memory start-up): opens the free list module (0x24C068;
// failure returns 0), then installs the memory functions (RwEngineInstance +0x108..+0x117: malloc, free, realloc,
// calloc): a copy of the caller's four if given (copied with unaligned 8-byte moves), else the defaults 0x24CA30,
// 0x315218 (free), 0x24CA50, 0x24CA70. Returns 1.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24CA90, MemoryModuleOpen, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint64_t userFuncs = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x24C068u);
    if (reg64(ctx, 2) == 0)
        return ret(ctx, 0);
    const uint32_t memoryFuncs = rw_engine::kGlobals + 0x108u;
    if (userFuncs != 0)
    {
        const uint32_t from = static_cast<uint32_t>(userFuncs);
        uint8_t bytes[16];
        for (uint32_t i = 0; i < 16; ++i)
            bytes[i] = g.ld8(from + i);
        for (uint32_t i = 0; i < 16; ++i)
            g.st8(memoryFuncs + i, bytes[i]);
        uint64_t low = 0, high = 0;
        for (int i = 7; i >= 0; --i)
        {
            low = (low << 8) | bytes[i];
            high = (high << 8) | bytes[8 + i];
        }
        setReg64(ctx, 3, low);
        setReg64(ctx, 4, high);
        return ret(ctx, 1);
    }
    g.st32(memoryFuncs + 0xCu, 0x24CA70u);
    g.st32(memoryFuncs + 0x0u, 0x24CA30u);
    g.st32(memoryFuncs + 0x4u, 0x315218u);
    g.st32(memoryFuncs + 0x8u, 0x24CA50u);
    setReg(ctx, 3, rw_engine::kGlobals);
    setReg(ctx, 4, 0x24CA30u);
    setReg(ctx, 5, 0x315218u);
    setReg(ctx, 6, 0x24CA50u);
    return ret(ctx, 1);
}
