// 0x31FE98 Bfree31FE98 (r, v): mprec's Bfree: pushes bigint v on the free list for its size, r->+0x4C[v->+4] (v->+0 = the old
// head); v0 = r->+0x4C (left as it was for a null v)
#include "decomp_d.h"

PS2X_DECOMP(0x31FE98, Bfree31FE98, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t r = arg(ctx, 0), v = arg(ctx, 1);
    if (reg64(ctx, 5) == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t k = g.ld32(v + 4) << 2;
    g.st32(v, g.ld32(k + g.ld32(r + 0x4C)));
    const uint32_t list = g.ld32(r + 0x4C);
    g.st32(k + list, v);
    ret(ctx, list);
}
