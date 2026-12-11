// 0x257128 SetRangeAllSame(obj, src): copies the 16 bytes at src (any alignment) to obj+0x18, then u8 obj+3 = 1 if
// the floats at +0x18, +0x1C and +0x20 are all equal, else 0. Returns obj; f0 = the last float compared.
#include "upper_fpu.h"

PS2X_DECOMP(0x257128, SetRangeAllSame, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), src = arg(ctx, 1);
    uint8_t buf[16];
    for (uint32_t i = 0; i < 16; ++i)
        buf[i] = g.ld8(src + i);
    for (uint32_t i = 0; i < 16; ++i)
        g.st8(obj + 0x18 + i, buf[i]);
    const float a = g.ldf(obj + 0x18);
    float b = g.ldf(obj + 0x1C);
    bool same = false;
    if (eq_s(a, b))
    {
        b = g.ldf(obj + 0x20);
        same = eq_s(a, b);
    }
    ctx->f[0] = b;
    g.st8(obj + 3, same ? 1 : 0);
    ret(ctx, obj);
}
