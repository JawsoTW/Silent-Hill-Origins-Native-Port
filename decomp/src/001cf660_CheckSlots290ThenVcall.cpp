// 0x1CF660 CheckSlots290ThenVcall(obj): the three words at obj+0x290..+0x298 are compared with the three at 0x6A07F8.
// If all match: obj+0x284 = obj+0x27C = 1 and the virtual function in the slot at +0x50 of the table (word at h+0x34)
// of h = word at obj+0x264: {s16 this-adjust, function at +0x54} is called as fn(h + adjust, 2, h). If not:
// 0x1CF710(obj), then fn(h + adjust, 3, h).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF660, CheckSlots290ThenVcall, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    bool same = true;
    uint32_t last = 0;
    for (uint32_t i = 0; i < 3; ++i)
    {
        last = g.ld32(0x6A07F8u + i * 4u);
        if (g.ld32(obj + 0x290u + i * 4u) != last)
            same = false;
    }
    if (same)
    {
        g.st32(obj + 0x284u, 1);
        g.st32(obj + 0x27Cu, 1);
        setReg(ctx, 7, 1);
    }
    else
    {
        setReg(ctx, 3, last);
        setReg(ctx, 5, 0xFFFFFFFFu); // the loop's counter, left at -1
        setReg(ctx, 6, 0x6A0804u);   // and its table pointer
        setReg(ctx, 7, 0);
        setReg64(ctx, 4, obj64);
        call(rdram, ctx, runtime, 0x1CF710u);
    }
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
    retVoid(ctx);
}
