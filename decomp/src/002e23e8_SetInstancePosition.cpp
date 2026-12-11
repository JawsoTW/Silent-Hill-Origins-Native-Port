// 0x2E23E8 SetInstancePosition(instance, unused, value): stores the word *value as the play position (+0x60) and,
// when the instance has a channel (+0x48), passes it on (SetChannelWord 0x2D9C98(channel, 7, 1, position)).
// Returns the instance.
// 0x20-byte frame: ra +0, s0 +0x10. Reached only through a pointer (a setter table).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2E23E8, SetInstancePosition, ps2x_decomp::Calls)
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
    g.st32(instance + 0x60u, g.ld32(value));
    if (const uint32_t channel = g.ld32(instance + 0x48u); channel != 0)
    {
        setReg(ctx, 4, channel);
        setReg(ctx, 5, 7);
        setReg(ctx, 6, 1);
        setReg(ctx, 7, g.ld32(value));
        call(rdram, ctx, runtime, 0x2D9C98u);
    }
    setReg64(ctx, 2, instance64);
    setReg64(ctx, 31, ra);
    retVoid(ctx);
}
