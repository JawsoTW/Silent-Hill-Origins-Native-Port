// 0x2EBD08 GetState13E8 (obj, unused, out): copies the 0x30 bytes at obj + 0x13E8 to out (doublewords, any alignment); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBD08, GetState13E8, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0) + 0x13E8, out = arg(ctx, 2);
    uint64_t w[4];
    for (uint32_t i = 0; i < 4; ++i)
        w[i] = g.ldu64(obj + 8 * i);
    for (uint32_t i = 0; i < 4; ++i)
        g.stu64(out + 8 * i, w[i]);
    const uint64_t w4 = g.ldu64(obj + 0x20), w5 = g.ldu64(obj + 0x28);
    g.stu64(out + 0x20, w4);
    g.stu64(out + 0x28, w5);
    ret(ctx, arg(ctx, 0));
}
