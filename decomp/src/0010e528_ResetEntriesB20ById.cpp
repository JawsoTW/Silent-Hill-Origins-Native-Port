// 0x10E528 ResetEntriesB20ById(obj, id): every one of the 64 0x1C-byte entries from obj+0xB20 whose +4 is id (whole
// register compared) gets +0..+0x10 = 0 and the float +0x14 = 1.0. Returns 0 (f0 = 1.0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10E528, ResetEntriesB20ById, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t e = arg(ctx, 0) + 0xB20;
    ctx->f[0] = 1.0f;
    for (int i = 0; i < 64; ++i, e += 0x1C)
    {
        if (sext(g.ld32(e + 4)) != reg64(ctx, 5))
            continue;
        g.st32(e, 0);
        g.st32(e + 4, 0);
        g.st32(e + 0x10, 0);
        g.st32(e + 0xC, 0);
        g.st32(e + 8, 0);
        g.stf(e + 0x14, 1.0f);
    }
    ret(ctx, 0);
}
