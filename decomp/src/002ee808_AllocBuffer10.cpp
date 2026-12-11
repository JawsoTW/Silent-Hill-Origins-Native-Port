// 0x2EE808 AllocBuffer10 (obj): obj->+0x10 = 0x24A160(4, obj->+4 | 0x40000); when that worked clears obj->+0x14 and returns
// obj, else 0
#include "decomp_d.h"

PS2X_DECOMP(0x2EE808, AllocBuffer10, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t p = jal(rdram, ctx, runtime, 0x24A160u, {4u, g.ld32(obj + 4) | 0x40000u});
    const uint64_t ok = reg64(ctx, 2);
    g.st32(obj + 0x10, p);
    if (ok == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(obj + 0x14, 0);
    ret(ctx, obj);
}
