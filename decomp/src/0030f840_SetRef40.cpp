// 0x30F840 SetRef40 (obj, ref): nothing when ref is already obj->+0x40; else 0x3101E8(old), obj->+0x40 = ref, and ref->+0x90 += 1
// when ref != 0 (v0 = the new count)
#include "decomp_d.h"

PS2X_DECOMP(0x30F840, SetRef40, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), ref = arg(ctx, 1);
    const uint64_t ref64 = reg64(ctx, 5);
    const uint32_t old = g.ld32(obj + 0x40);
    if (sext(old) == ref64)
    {
        retVoid(ctx);
        return;
    }
    jal(rdram, ctx, runtime, 0x3101E8u, {old});
    g.st32(obj + 0x40, ref);
    if (ref64 == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t count = g.ld32(ref + 0x90) + 1;
    g.st32(ref + 0x90, count);
    ret(ctx, count);
}
