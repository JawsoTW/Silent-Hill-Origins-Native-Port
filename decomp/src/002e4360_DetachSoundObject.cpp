// 0x2E4360 DetachSoundObject (s): 0x2E43F8(s) and 0x2DF5D8(s); then by the flags +0xC: 8 without 0x20 puts s->+0x50 back on the pool
// 0x708360 (0x2E07A8), 4 without 0x10 puts s->+0x4C back on 0x708338, and 2 puts s itself back on 0x708310
#include "decomp_d.h"

PS2X_DECOMP(0x2E4360, DetachSoundObject, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint64_t s64 = reg64(ctx, 4);
    const uint32_t s = static_cast<uint32_t>(s64);
    jal(rdram, ctx, runtime, 0x2E43F8u);
    setReg64(ctx, 4, s64);
    jal(rdram, ctx, runtime, 0x2DF5D8u);
    uint32_t flags = g.ld32(s + 0xC);
    if ((flags & 8) != 0 && (flags & 0x20) == 0)
    {
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708360u, g.ld32(s + 0x50)});
        flags = g.ld32(s + 0xC);
    }
    if ((flags & 4) != 0 && (flags & 0x10) == 0)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708338u, g.ld32(s + 0x4C)});
    setReg64(ctx, 5, s64);
    if ((g.ld32(s + 0xC) & 2) != 0)
        jal(rdram, ctx, runtime, 0x2E07A8u, {0x708310u});
    else
        setReg(ctx, 2, 0); // v0 is left holding the clear bit (the function returns nothing)
    retVoid(ctx);
}
