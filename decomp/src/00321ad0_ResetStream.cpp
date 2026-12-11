// 0x321AD0 ResetStream(obj): p+0x48 (64-bit) = 0, p+4 = 0x2000; returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x321AD0, ResetStream, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 1);
    g.st64(obj + 0x48, 0ull);
    g.st32(obj + 4, 0x2000u);
    ret(ctx, 0);
}
