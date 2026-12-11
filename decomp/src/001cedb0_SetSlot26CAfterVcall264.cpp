// 0x1CEDB0 SetSlot26CAfterVcall264(obj, value, i): calls the virtual function in the slot at +0x50 of the table (word
// at h+0x34) of h = word at obj+0x264: {s16 this-adjust, function at +0x54}, as fn(h + adjust, 1, i, h). Then p =
// obj+0x26C + i*4: the old word at p goes to obj+0x284, p = value, obj+0x280 = 1. Returns p.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CEDB0, SetSlot26CAfterVcall264, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1), i = arg(ctx, 2);
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 7, h);
    setReg(ctx, 5, 1);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    const uint32_t p = obj + 0x26Cu + (i << 2);
    g.st32(obj + 0x284u, g.ld32(p));
    g.st32(p, value);
    g.st32(obj + 0x280u, 1);
    ret(ctx, p);
}
