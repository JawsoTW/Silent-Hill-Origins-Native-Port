// 0x2A9CC0 DrawWithTransform (obj, xf, a2, a3): obj's class (+0x5C) slot +0x10 is called as (obj, m, a2, a3); m is xf as given when the
// class flags (+0x40) have bit 1 or obj->+0xC has 0x20000, else obj itself when xf is 0, else 0x24B670(tmp, obj, xf) (a
// 0x40-byte matrix on the stack)
#include "decomp_d.h"

PS2X_DECOMP(0x2A9CC0, DrawWithTransform, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4), a2 = reg64(ctx, 6), a3 = reg64(ctx, 7);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    Frame frame(ctx, 0x80);
    uint64_t m = reg64(ctx, 5);
    if ((g.ld32(g.ld32(obj + 0x5C) + 0x40) & 2) == 0 && (g.ld32(obj + 0xC) & 0x20000u) == 0)
    {
        if (m == 0)
            m = obj64;
        else
        {
            setReg(ctx, 4, frame.at(0));
            setReg64(ctx, 5, obj64);
            setReg64(ctx, 6, m);
            jal(rdram, ctx, runtime, 0x24B670u);
            m = reg64(ctx, 2);
        }
    }
    const uint32_t draw = g.ld32(g.ld32(obj + 0x5C) + 0x10);
    setReg64(ctx, 4, obj64);
    setReg64(ctx, 5, m);
    setReg64(ctx, 6, a2);
    setReg64(ctx, 7, a3);
    jal(rdram, ctx, runtime, draw);
    retVoid(ctx);
}
