// 0x1BE310 PlayInFreeSlot_1BE310(obj, sound*): s = the first free of the 6 slots at obj+0x368 {handle, busy}, or -1;
// 0x1F1078(slot handle, *sound, scan index, 35.0f, 1.5443f); the slot becomes busy and s is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE310, PlayInFreeSlot_1BE310, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t sound = g.ld32(arg(ctx, 1));
    const uint32_t slots = obj + 0x36Cu;
    int32_t s = -1;
    uint32_t i = 0;
    if (g.ld32(slots) == 0)
        s = 0;
    else
    {
        for (i = 1; i < 6u; ++i)
            if (g.ld32(slots + i * 8u) == 0)
            {
                s = static_cast<int32_t>(i);
                break;
            }
    }
    const uint32_t off = static_cast<uint32_t>(s) << 3;
    ctx->f[12] = asFloat(0x420C0000u);
    ctx->f[13] = asFloat(0x3FC5ABBFu);
    call(rdram, ctx, runtime, 0x1F1078u, {g.ld32(obj + off + 0x368u), sound, i});
    g.st32(slots + off, 1);
    ret(ctx, static_cast<uint32_t>(s));
}
