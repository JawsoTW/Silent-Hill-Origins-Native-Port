// 0x181E48 InitHeader52(obj, a, b): obj = {a, b, 0x52, 0}; returns 0x52.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181E48, InitHeader52, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 8, 0x52);
    g.st32(obj, arg(ctx, 1));
    g.st32(obj + 4, arg(ctx, 2));
    g.st32(obj + 0xC, 0);
    ret(ctx, 0x52);
}
