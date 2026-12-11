// 0x21BD90 InitHeapBlock(obj, p, value): block+4 = size, block+0 = 0, heap+0xC = block; returns heap.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21BD90, InitHeapBlock, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1), value = arg(ctx, 2);
    g.st32(p + 4, value);
    g.st32(p, 0);
    g.st32(obj + 0xC, p);
    setReg64(ctx, 2, reg64(ctx, 4)); // returns obj (the whole register)
    retVoid(ctx);
}
