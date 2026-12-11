// 0x1CDC18 CheckSlots278ThenVcall(obj): the six words at obj+0x278..+0x28C are compared with the six at 0x6A0268. If
// all match: obj+0x290 = 1 and the virtual function in the slot at +0x50 of the table (word at h+0x34) of h = word at
// obj+0x264: {s16 this-adjust, function at +0x54} is called as fn(h + adjust, 2, h). If not: fn(h + adjust, 3, h),
// then 0x1CDCC8(obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CDC18, CheckSlots278ThenVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    bool same = true;
    for (uint32_t i = 0; i < 6; ++i)
        if (g.ld32(obj + 0x278u + i * 4u) != g.ld32(0x6A0268u + i * 4u))
            same = false;
    if (same)
        g.st32(obj + 0x290u, 1);
    setReg(ctx, 7, same ? 1u : 0u); // the loop's match flag, left in a3
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 6, h);
    setReg(ctx, 5, same ? 2u : 3u);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    if (!same)
    {
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1CDCC8u);
    }
    retVoid(ctx);
}
