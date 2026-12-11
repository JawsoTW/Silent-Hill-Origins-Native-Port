// 0x1A7FF0 Call1A7678XZ(a, p): 0x1A7678(a, &{p.x, p.z}) (floats +0 and +8 of p copied to the stack: 0x20-byte frame,
// return address at +0x10).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1A7FF0, Call1A7678XZ, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t p = arg(ctx, 1);
    Frame f(ctx, 0x20);
    g.st64(f.at(0x10), reg64(ctx, 31));
    const float z = g.ldf(p + 8u), x = g.ldf(p);
    g.stf(f.at(4), z);
    g.stf(f.at(0), x);
    ctx->f[1] = z;
    ctx->f[0] = x;
    setReg64(ctx, 2, reg64(ctx, 5));
    setReg(ctx, 5, f.at(0));
    call(rdram, ctx, runtime, 0x1A7678u);
    retVoid(ctx);
}
