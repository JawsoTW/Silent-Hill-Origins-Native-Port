// 0x2F0158 SetTransformKey (track, key, time, src; f12 = value): key->+0 = time, +4 = f12; the transform at key+8 is copied from src by
// the track type's reader: 0x2F0560 when track->+0->+0 is the type at 0x6862C8 (and only when that gives 0, the next
// check), 0x2F0858 when it is the type at 0x6862F8; returns 0
#include "decomp_d.h"

PS2X_DECOMP(0x2F0158, SetTransformKey, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t track = arg(ctx, 0), key = arg(ctx, 1);
    const uint64_t time = reg64(ctx, 6), src64 = reg64(ctx, 7);
    const uint32_t typeA = g.ld32(0x6862C8u);
    const uint32_t desc = g.ld32(track);
    g.st32(key, static_cast<uint32_t>(time));
    const uint32_t type = g.ld32(desc);
    g.stf(key + 4, ctx->f[12]);
    if (type == typeA)
    {
        setReg(ctx, 4, key + 8);
        setReg64(ctx, 5, src64);
        jal(rdram, ctx, runtime, 0x2F0560u);
        if (reg64(ctx, 2) != 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (g.ld32(g.ld32(track)) == g.ld32(0x6862F8u))
    {
        setReg(ctx, 4, key + 8);
        setReg64(ctx, 5, src64);
        jal(rdram, ctx, runtime, 0x2F0858u);
    }
    ret(ctx, 0);
}
