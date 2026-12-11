// 0x276380 CreateElementArray(count, size): allocates a 0x4C-byte header plus count elements of size bytes
// (RwEngineInstance malloc 0x7310D0, hint 0x3001B) and sets the header up: count +0x2C, size +0x20 / +0x24,
// -1.0 at +0x14, -1 at +0x28, +0x38 = itself, the rest 0. No null check (as in the game). Returns the block.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276380, CreateElementArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t count = arg(ctx, 0), size = arg(ctx, 1);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count * size + 0x4Cu, 0x3001B});
    setReg(ctx, 3, block);
    g.st32(block + 0x2Cu, count);
    g.st32(block + 0x20u, size);
    g.st32(block + 0x24u, size);
    g.st32(block + 0x14u, 0xBF800000u); // -1.0f
    g.st32(block + 0x28u, 0xFFFFFFFFu);
    for (uint32_t o : {0x00u, 0x08u, 0x04u, 0x0Cu, 0x10u, 0x18u, 0x1Cu, 0x30u, 0x34u})
        g.st32(block + o, 0);
    g.st32(block + 0x38u, block);
    for (uint32_t o : {0x3Cu, 0x44u, 0x40u, 0x48u})
        g.st32(block + o, 0);
    ctx->f[0] = -1.0f;
    setReg(ctx, 4, 0xFFFFFFFFu);
    return ret(ctx, block);
}
