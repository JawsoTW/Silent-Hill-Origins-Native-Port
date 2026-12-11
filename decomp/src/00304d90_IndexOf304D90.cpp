// 0x304D90 IndexOf304D90 (obj, out, item): when obj and obj->+0 are set, *out == -1 and item and item->+0 are set:
// i = 0x3040D0(obj, item) (its index); i != -1: *out = i, returns obj. Otherwise 0
#include "decomp_d.h"

PS2X_DECOMP(0x304D90, IndexOf304D90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), out = arg(ctx, 1), item = arg(ctx, 2);
    if (obj == 0 || g.ld32(obj) == 0 || out == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t cur = g.ld32(out);
    if (cur != 0xFFFFFFFFu || item == 0 || g.ld32(item) == 0)
    {
        ret(ctx, 0);
        return;
    }
    jal(rdram, ctx, runtime, 0x3040D0u, {obj, item});
    if (reg64(ctx, 2) == sext(cur))
    {
        ret(ctx, 0);
        return;
    }
    g.st32(out, reg(ctx, 2));
    ret(ctx, obj);
}
