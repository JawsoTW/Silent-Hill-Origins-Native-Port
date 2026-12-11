// 0x24A008 SelectDeviceBlock(x, offset): counts up 0x6B3F5C, remembers offset at 0x6B3F58 and resets the engine
// block at 0x730FC8 + offset (+0 = 0, +4 = 0x80000000); returns x.
#include "ps2x_decomp.h"
#include "rw_engine.h"

PS2X_DECOMP(0x24A008, SelectDeviceBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t offset = arg(ctx, 1);
    const uint32_t block = offset + rw_engine::kGlobals;
    g.st32(0x6B3F5Cu, g.ld32(0x6B3F5Cu) + 1u);
    g.st32(block + 4u, 0x80000000u);
    g.st32(0x6B3F58u, offset);
    g.st32(block, 0);
    setReg(ctx, 3, block);
    setReg(ctx, 6, 0x80000000u);
    setReg(ctx, 1, 0x6B0000u);
    return ret(ctx, reg64(ctx, 4));
}
