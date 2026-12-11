// 0x2A8240 GetPosition40(obj, p): copies the 3 floats at obj+0x40 to out; returns out (f0 = the second one, as the
// code leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2A8240, GetPosition40, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), p = arg(ctx, 1);
    const float t1 = g.ldf(obj + 0x40);
    g.stf(p, t1);
    const float t2 = g.ldf(obj + 0x44);
    g.stf(p + 4, t2);
    const float t3 = g.ldf(obj + 0x48);
    g.stf(p + 8, t3);
    ctx->f[0] = t2;
    setReg64(ctx, 2, reg64(ctx, 5)); // returns p (the whole register)
    retVoid(ctx);
}
