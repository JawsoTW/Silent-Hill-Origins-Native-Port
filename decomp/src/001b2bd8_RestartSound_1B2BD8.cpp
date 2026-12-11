// 0x1B2BD8 RestartSound_1B2BD8(obj): when obj has a sound +0x210, runs 0x247148(sound, 1), sets +0x214 = 1 and
// calls 0x1D8738(sound). The function list runs this entry on into the next functions; only this first function
// is written here.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B2BD8, RestartSound_1B2BD8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x20);
    {
        uint64_t q[2];
        std::memcpy(q, &ctx->r[16], 16);
        g.st64(f.at(0x10u), q[0]);
        g.st64(f.at(0x18u), q[1]);
        g.st64(f.at(0u), reg64(ctx, 31));
    }
    if (g.ld32(obj + 0x210u) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x247148u, {g.ld32(obj + 0x210u), 1});
    g.st32(obj + 0x214u, 1);
    call(rdram, ctx, runtime, 0x1D8738u, {g.ld32(obj + 0x210u)});
    retVoid(ctx);
}
