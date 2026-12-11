// 0x1CEE28 CheckSlots26CThenVcall(obj): the five words at obj+0x26C..+0x27C are compared with the words at +0x1C of
// the five 0x30-byte records at 0x6A04E8. If all match: obj+0x268 = 1; the virtual function in the slot at +0x50 of
// the table (word at h+0x34) of h = word at obj+0x264: {s16 this-adjust, function at +0x54}, as fn(h + adjust, 3, h);
// obj+0x288 = 1, obj+0x28C = 0. Returns 1 if they matched, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CEE28, CheckSlots26CThenVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    uint32_t same = 1;
    for (uint32_t i = 0; i < 5; ++i)
        if (g.ld32(obj + 0x26Cu + i * 4u) != g.ld32(0x6A0504u + i * 0x30u))
            same = 0;
    if (same == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x264u);
    g.st32(obj + 0x268u, 1);
    setReg(ctx, 6, h);
    setReg(ctx, 5, 3);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    g.st32(obj + 0x288u, 1);
    g.st32(obj + 0x28Cu, 0);
    ret(ctx, 1);
}
