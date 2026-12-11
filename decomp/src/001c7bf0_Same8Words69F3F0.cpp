// 0x1C7BF0 Same8Words69F3F0(obj): 1 if the 8 words at obj+0x278 equal the 8 at 0x69F3F0, else 0 (all 8 compared).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C7BF0, Same8Words69F3F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t a = arg(ctx, 0) + 0x278u, b = 0x69F3F0u;
    uint32_t same = 1;
    for (int k = 0; k < 8; ++k, a += 4, b += 4)
        if (g.ld32(a) != g.ld32(b))
            same = 0;
    ret(ctx, same);
}
