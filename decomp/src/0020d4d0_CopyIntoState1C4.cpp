// 0x20D4D0 CopyIntoState1C4(obj): with s = word obj+0x1C4: s+0x5C = word obj+0x138 (left in v0), s+0x60 = word
// obj+0x74.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20D4D0, CopyIntoState1C4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime}; // the state block (obj+0x1C4) may sit at any address, special ones included
    const uint32_t obj = arg(ctx, 0);
    const uint32_t state = ld32(rdram, obj + 0x1C4u);
    const uint32_t first = ld32(rdram, obj + 0x138u);
    g.st32(state + 0x5Cu, first);
    const uint32_t second = ld32(rdram, obj + 0x74u);
    g.st32(state + 0x60u, second);
    setReg(ctx, 5, state);
    setReg(ctx, 3, second);
    ret(ctx, first);
}
