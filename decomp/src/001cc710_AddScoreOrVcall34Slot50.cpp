// 0x1CC710 AddScoreOrVcall34Slot50(obj, i, add): if the word at obj+0x274 + i*4, plus add, is <= 100, returns 1.
// Else calls the virtual function in the slot at +0x50 of the table (word at h+0x34) of h = word at obj+0x264:
// {s16 this-adjust, function at +0x54}, as fn(h + adjust, 4, h), and returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CC710, AddScoreOrVcall34Slot50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t slot = obj + (arg(ctx, 1) << 2);
    setReg(ctx, 5, slot);
    const int32_t v = static_cast<int32_t>(g.ld32(slot + 0x274u) + arg(ctx, 2));
    if (v < 0x65)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t h = g.ld32(obj + 0x264u);
    setReg(ctx, 6, h);
    setReg(ctx, 5, 4);
    const uint32_t table = g.ld32(h + 0x34u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x50u));
    const uint32_t fn = g.ld32(table + 0x54u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, h + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    ret(ctx, 0);
}
