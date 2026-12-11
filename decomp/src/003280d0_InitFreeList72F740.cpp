// 0x3280D0 InitFreeList72F740 (): makes the 64 16-byte entries at 0x72F740 a free list (each points at the next, the last at 0)
// with its head at 0x72FB40; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x3280D0, InitFreeList72F740, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t base = 0x72F740u;
    g.st32(0x72FB40u, base);
    for (int i = 63; i >= 0; --i)
        g.st32(base + 16 * i, base + 16 * (i + 1));
    g.st32(base + 0x3F0, 0);
    ret(ctx, 0);
}
