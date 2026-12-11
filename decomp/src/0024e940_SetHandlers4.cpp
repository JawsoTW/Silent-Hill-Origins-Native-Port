// 0x24E940 SetHandlers4(a, b, c, d): stores four function pointers at +8..+0x14 of the record at 0x730FC8 + the offset
// at gp-0x70F0; each 0 means its default (0x24E788, 0x24E6D0, 0x24E8C0, 0x24E820). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x24E940, SetHandlers4, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rec = 0x730FC8u + g.ld32(reg(ctx, 28) - 0x70F0u);
    static const uint32_t kDefault[4] = {0x24E788u, 0x24E6D0u, 0x24E8C0u, 0x24E820u};
    for (int i = 0; i < 4; ++i)
        g.st32(rec + 8 + i * 4, arg(ctx, i) != 0 ? arg(ctx, i) : kDefault[i]);
    ret(ctx, 1);
}
