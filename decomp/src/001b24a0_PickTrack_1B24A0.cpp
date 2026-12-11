// 0x1B24A0 PickTrack_1B24A0(obj): the old track named at (*0x339168)+0x148 (when non-empty, 0x312AE0) is found with
// 0x2052A8 and its +0x24 cleared; the new one is *0x3391E8 when (*0x33830C)+0x198 is set, else *0x3391E4: found the
// same way, its +0x24 = 1, and obj+0x148 = its name.
// The prologue's register saves (callees can see this stack).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1B24A0, PickTrack_1B24A0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    Frame f(ctx, 0x30);
    {
        uint64_t q[4];
        std::memcpy(q, &ctx->r[16], 32);
        g.st64(f.at(0x20u), q[0]);
        g.st64(f.at(0x28u), q[1]);
        g.st64(f.at(0x10u), q[2]);
        g.st64(f.at(0x18u), q[3]);
        g.st64(f.at(0x0u), reg64(ctx, 31));
    }
    const uint32_t old = g.ld32(g.ld32(0x339168u) + 0x148u);
    if (old != 0)
    {
        call(rdram, ctx, runtime, 0x312AE0u, {old});
        if (reg64(ctx, 2) != 0)
        {
            call(rdram, ctx, runtime, 0x2052A8u, {old, 0, 0});
            if (reg64(ctx, 2) != 0)
                g.st32(reg(ctx, 2) + 0x24u, 0);
        }
    }
    const uint32_t name = g.ld32(g.ld32(0x33830Cu) + 0x198u) != 0 ? g.ld32(0x3391E8u) : g.ld32(0x3391E4u);
    const uint32_t found = call(rdram, ctx, runtime, 0x2052A8u, {name, 0, 0});
    setReg(ctx, 3, found);
    if (reg64(ctx, 2) != 0)
        g.st32(found + 0x24u, 1);
    g.st32(obj + 0x148u, name);
    ret(ctx, 1);
}
