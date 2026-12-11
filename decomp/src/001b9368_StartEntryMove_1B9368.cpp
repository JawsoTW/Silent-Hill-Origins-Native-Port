// 0x1B9368 StartEntryMove_1B9368(obj, which): entry = obj + which * 0x14: entry+0x2C4 = 1, +0x2C8 = 0, and both
// +0x2CC and +0x2D4 = entry+0x2D0 - 10 for which 0 or 2, + 10 otherwise. A leaf; returns the entry (v0).
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x1B9368, StartEntryMove_1B9368, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), which = arg(ctx, 1);
    const uint32_t entry = obj + which * 0x14u;
    g.st32(entry + 0x2C4u, 1);
    g.st32(entry + 0x2C8u, 0);
    const float from = g.ldf(entry + 0x2D0u);
    const float to = (which == 0 || which == 2) ? sub_s(from, 10.0f) : add_s(from, 10.0f);
    g.stf(entry + 0x2CCu, to);
    g.stf(entry + 0x2D4u, to);
    ctx->f[0] = to;
    ret(ctx, entry);
}
