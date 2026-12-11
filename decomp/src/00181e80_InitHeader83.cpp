// 0x181E80 InitHeader83(obj, value): obj = {value, 0, 83, 0}; returns 83.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181E80, InitHeader83, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    g.st32(obj + 8, 83u);
    g.st32(obj + 0xC, 0);
    g.st32(obj, value);
    g.st32(obj + 4, 0);
    ret(ctx, 83u);
}
