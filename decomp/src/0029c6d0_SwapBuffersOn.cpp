// 0x29C6D0 SwapBuffersOn(obj): swaps two pairs of buffer fields and sets flag 0x100 in obj+0; returns the flags.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C6D0, SwapBuffersOn, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t t1 = g.ld32(obj + 8);
    const uint32_t t2 = g.ld32(obj + 0x2C);
    const uint32_t t3 = g.ld32(obj);
    g.st32(obj + 0x2C, t1);
    const uint32_t t4 = g.ld32(obj + 0xC);
    const uint32_t t5 = g.ld32(obj + 0x24);
    g.st32(obj + 4, t2);
    g.st32(obj, t3 | 0x100u);
    g.st32(obj + 0xC, t5);
    g.st32(obj + 0x24, t4);
    g.st32(obj + 8, t2);
    ret(ctx, t3 | 0x100u);
}
