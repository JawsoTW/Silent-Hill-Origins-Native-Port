// 0x2EBC40 GetModeBlock698 (obj, unused, out): the reverse of SetModeBlock698: copies the mode block at obj + 0x698 out; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBC40, GetModeBlock698, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 2);
    g.st32(out, g.ld32(obj + 0x698));
    g.st16(out + 4, g.ld16(obj + 0x69C));
    g.st16(out + 6, g.ld16(obj + 0x69E));
    g.st32(out + 8, g.ld32(obj + 0x6A8));
    g.st32(out + 0xC, g.ld32(obj + 0x6AC));
    ret(ctx, obj);
}
