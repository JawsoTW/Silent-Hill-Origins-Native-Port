// 0x2DC160 SetId2DC160 (id): copies the 16 bytes at id to 0x7310D0; no id: puts the four default handlers 0x2DC2B8 0x315218
// 0x2DC2D8 0x2DC2F8 at 0x7310D0..0x7310DC instead. Returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2DC160, SetId2DC160, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    if (reg64(ctx, 4) == 0)
    {
        const uint32_t t = 0x730FC8u;
        g.st32(t + 0x114, 0x2DC2F8u);
        g.st32(t + 0x108, 0x2DC2B8u);
        g.st32(t + 0x10C, 0x315218u);
        g.st32(t + 0x110, 0x2DC2D8u);
        ret(ctx, 1);
        return;
    }
    const uint32_t id = arg(ctx, 0);
    const uint64_t lo = g.ldu64(id), hi = g.ldu64(id + 8);
    g.stu64(0x7310D0u, lo);
    g.stu64(0x7310D8u, hi);
    ret(ctx, 1);
}
