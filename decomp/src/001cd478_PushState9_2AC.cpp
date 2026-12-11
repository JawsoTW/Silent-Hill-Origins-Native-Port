// 0x1CD478 PushState9_2AC(obj): the 4 states at obj+0x2AC: the first 9 becomes the word at obj+0x2A8 (returns it);
// with no 9, the states move down one place and the last becomes that word (returns 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CD478, PushState9_2AC, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t states = obj + 0x2ACu;
    for (uint32_t k = 0; k < 4; ++k)
        if (g.ld32(states + k * 4u) == 9)
        {
            const uint32_t v = g.ld32(obj + 0x2A8u);
            g.st32(states + k * 4u, v);
            ret(ctx, v);
            return;
        }
    for (uint32_t k = 0; k < 4; ++k)
    {
        if (k > 0)
            g.st32(states + (k - 1u) * 4u, g.ld32(states + k * 4u));
        if (k == 3)
            g.st32(obj + 0x2B8u, g.ld32(obj + 0x2A8u));
    }
    ret(ctx, 0);
}
