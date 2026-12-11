// 0x2D6EF8 SetRef4 (obj, ref): 0x2D7000(old ref) when there was one, obj->+4 = ref, then ref->+0x50 += 1 when ref != 0
// (v0 = the new count)
#include "decomp_d.h"

PS2X_DECOMP(0x2D6EF8, SetRef4, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1);
    const uint64_t ref64 = reg64(ctx, 5);
    const uint32_t old = g.ld32(obj + 4);
    if (old != 0)
        jal(rdram, ctx, runtime, 0x2D7000u, {old});
    g.st32(obj + 4, ref);
    if (ref64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = g.ld32(ref + 0x50) + 1;
    g.st32(ref + 0x50, count);
    ret(ctx, count);
}
