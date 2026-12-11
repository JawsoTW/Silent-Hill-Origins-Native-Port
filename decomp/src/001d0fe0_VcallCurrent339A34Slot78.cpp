// 0x1D0FE0 VcallCurrent339A34Slot78(): if there is an object at 0x339A34, calls its virtual function in the slot at
// +0x78 of its table (word at obj+0x258): {s16 this-adjust, function at +0x7C}, with this = obj + adjust and a1 = obj.
// Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0FE0, VcallCurrent339A34Slot78, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = g.ld32(0x339A34u);
    setReg(ctx, 5, obj);
    if (obj != 0)
    {
        const uint32_t table = g.ld32(obj + 0x258u);
        const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x78u));
        const uint32_t fn = g.ld32(table + 0x7Cu);
        setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
        call(rdram, ctx, runtime, fn);
    }
    ret(ctx, 1);
}
