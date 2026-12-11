// 0x1D04D8 VcallNamed6A0928SlotF8(owner, x): for a non-null owner (whole register), obj = 0x1B2650(owner, 0x6A0928 (a
// name)); if found, calls obj's virtual function in the slot at +0xF8 of its table (word at obj+0x258): {s16
// this-adjust, function at +0xFC}, as fn(obj + adjust, x, obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D04D8, VcallNamed6A0928SlotF8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 5);
    if (reg64(ctx, 4) == 0)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x1B2650u, {arg(ctx, 0), 0x6A0928u});
    const uint64_t obj = reg64(ctx, 2);
    setReg64(ctx, 6, obj);
    setReg64(ctx, 5, x);
    if (obj == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t table = g.ld32(o + 0x258u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0xF8u));
    const uint32_t fn = g.ld32(table + 0xFCu);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
