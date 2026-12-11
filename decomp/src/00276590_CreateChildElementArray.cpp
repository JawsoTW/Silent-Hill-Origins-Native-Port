// 0x276590 CreateChildElementArray(parent, owner, count, size): like CreateElementArray (0x276380) for an array
// that belongs to parent: size -1 takes the parent's (+0x20); the header gets parent +0x38, owner +0x34 and 1 at
// +0x30. Returns the block (no null check).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x276590, CreateChildElementArray, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t parent = arg(ctx, 0), owner = arg(ctx, 1), count = arg(ctx, 2);
    uint32_t size = arg(ctx, 3);
    if (reg64(ctx, 7) == sext(0xFFFFFFFFu))
        size = g.ld32(parent + 0x20u);
    const uint32_t block = call(rdram, ctx, runtime, g.ld32(0x7310D0u), {count * size + 0x4Cu, 0x3001B});
    setReg(ctx, 3, block);
    g.st32(block + 0x2Cu, count);
    g.st32(block + 0x28u, 0xFFFFFFFFu);
    g.st32(block + 0x20u, size);
    g.st32(block + 0x38u, parent);
    g.st32(block + 0x34u, owner);
    g.st32(block + 0x24u, size);
    g.st32(block + 0x14u, 0xBF800000u); // -1.0f
    g.st32(block + 0x30u, 1);
    for (uint32_t o : {0x00u, 0x08u, 0x04u, 0x0Cu, 0x10u, 0x18u, 0x1Cu, 0x3Cu, 0x44u, 0x40u, 0x48u})
        g.st32(block + o, 0);
    ctx->f[0] = -1.0f;
    setReg(ctx, 4, 1);
    return ret(ctx, block);
}
