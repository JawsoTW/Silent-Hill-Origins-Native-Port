// 0x2E1498 IsAtEnd(obj): 1 when the word that obj+8 points to equals obj+0xC, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E1498, IsAtEnd, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    ret(ctx, (g.ld32(g.ld32(obj + 8)) ^ g.ld32(obj + 0xC)) == 0 ? 1u : 0u);
}
