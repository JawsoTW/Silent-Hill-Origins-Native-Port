// 0x2E2220 SetInstanceMinDistance(instance, unused, value): stores the float *value as its minimum distance (+0x88) and, when the
// instance has a channel (+0x48), passes it on (SetChannelFloat 0x2D9D48(channel, 2, 1) with the value in f12).
// Returns the instance; f0 = the value (when nothing is called after it).
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E2220, SetInstanceMinDistance, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t instance64 = reg64(ctx, 4);
    const uint32_t instance = reg(ctx, 4), value = reg(ctx, 6);
    Frame f(ctx, 0x20);
    const uint32_t sp = f.at(0);
    uint64_t s0[2]; // the game's sq of s0: all 16 bytes
    std::memcpy(s0, &ctx->r[16], sizeof s0);
    g.st64(sp + 0x10u, s0[0]);
    g.st64(sp + 0x18u, s0[1]);
    const uint64_t ra = reg64(ctx, 31);
    g.st64(sp, ra);
    ctx->f[0] = g.ldf(value);
    g.stf(instance + 0x88u, ctx->f[0]);
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        ctx->f[12] = g.ldf(value);
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 2);
        setReg(ctx, 6, 1);
        call(rdram, ctx, runtime, 0x2D9D48u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
