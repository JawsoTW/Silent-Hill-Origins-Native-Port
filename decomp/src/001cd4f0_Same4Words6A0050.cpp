// 0x1CD4F0 Same4Words6A0050(obj): 1 if the 4 words at obj+0x2AC equal the 4 at 0x6A0050, else 0 (all 4 compared).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CD4F0, Same4Words6A0050, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t same = 1;
    for (uint32_t i = 0; i < 4; ++i)
        if (g.ld32(obj + 0x2ACu + i * 4u) != g.ld32(0x6A0050u + i * 4u))
            same = 0;
    ret(ctx, same);
}
