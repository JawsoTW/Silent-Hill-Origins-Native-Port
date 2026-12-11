// 0x101890 FlipBuffersDC(obj): flips obj+0xDC between 0 and 1 and points obj+0x184 / +0x180 at the old / new 64-byte
// half (obj+0x100 + 64 * index); when obj+0x1D0 is 0 also obj+0x198 = +0x28 of the new half (returned). Else returns
// the old half.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x101890, FlipBuffersDC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t cur = g.ld32(obj + 0xDC);
    const uint32_t busy = g.ld32(obj + 0x1D0);
    const uint32_t next = cur ^ 1;
    const uint32_t oldHalf = obj + (cur << 6) + 0x100, newHalf = obj + (next << 6) + 0x100;
    g.st32(obj + 0x184, oldHalf);
    g.st32(obj + 0xDC, next);
    g.st32(obj + 0x180, newHalf);
    if (busy != 0)
        return ret(ctx, oldHalf);
    const uint32_t v = g.ld32(newHalf + 0x28);
    g.st32(obj + 0x198, v);
    ret(ctx, v);
}
