// 0x1D64C8 VcallOf1D2C60Slot88(x, ...): obj = 0x1D2C60(x, ...); if found (whole register), calls obj's virtual
// function in the slot at +0x88 of its table (word at obj+8): {s16 this-adjust, function at +0x8C}, as
// fn(obj + adjust, x, obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D64C8, VcallOf1D2C60Slot88, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 4);
    call(rdram, ctx, runtime, 0x1D2C60u);
    const uint64_t obj = reg64(ctx, 2);
    setReg64(ctx, 6, obj);
    setReg64(ctx, 5, x);
    if (obj == 0)
    {
        retVoid(ctx);
        return;
    }
    const uint32_t o = static_cast<uint32_t>(obj);
    const uint32_t table = g.ld32(o + 8u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x88u));
    const uint32_t fn = g.ld32(table + 0x8Cu);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, o + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
