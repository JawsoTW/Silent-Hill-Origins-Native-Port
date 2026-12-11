// 0x1F2330 ResetBuffers(obj): zeroes obj+0, +0x804, +0x808, +0x1D0C, +0x1D10, +0x2714 to +0x2720.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F2330, ResetBuffers, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x2718, 0);
    g.st32(obj + 0x271C, 0);
    g.st32(obj + 0x2720, 0);
    g.st32(obj, 0);
    g.st32(obj + 0x804, 0);
    g.st32(obj + 0x808, 0);
    g.st32(obj + 0x1D0C, 0);
    g.st32(obj + 0x1D10, 0);
    g.st32(obj + 0x2714, 0);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
