// 0x202AB0 TakeFromPool_202CB8(mgr, i): 0 unless 1 <= i <= 64 (whole register); pool = (mgr+0x14)[i]; when its free
// list (+4) is empty, 0x202CB8(mgr, pool) refills it (still empty -> 0). Takes the first free item: +0x18 (free) -1,
// +0x14 (used) +1, +0x10 = max(+0x10, used), the global used size at 0x5C0280 += item size (+8). Returns the item.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x202AB0, TakeFromPool_202CB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const int64_t i = static_cast<int64_t>(reg64(ctx, 5));
    if (i <= 0)
        return ret(ctx, 0);
    if (!(i < 0x41))
        return ret(ctx, 0);
    const uint32_t pool = g.ld32((static_cast<uint32_t>(i) << 2) + g.ld32(arg(ctx, 0) + 0x14u));
    if (g.ld32(pool + 4u) == 0)
    {
        setReg64(ctx, 5, pool);
        call(rdram, ctx, runtime, 0x202CB8u);
        if (g.ld32(pool + 4u) == 0)
            return ret(ctx, 0);
    }
    const uint32_t freeN = g.ld32(pool + 0x18u);
    const uint32_t used = g.ld32(pool + 0x14u);
    const uint32_t item = g.ld32(pool + 4u);
    g.st32(pool + 0x18u, freeN - 1u);
    const uint32_t u = used + 1u;
    const int32_t hi = static_cast<int32_t>(g.ld32(pool + 0x10u));
    const uint32_t next = g.ld32(item);
    g.st32(pool + 0x14u, u);
    g.st32(pool + 4u, next);
    if (hi < static_cast<int32_t>(u))
        g.st32(pool + 0x10u, u);
    const uint32_t size = g.ld32(pool + 8u);
    g.st32(0x5C0280u, g.ld32(0x5C0280u) + size);
    ret(ctx, item);
}
