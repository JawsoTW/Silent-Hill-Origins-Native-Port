// 0x1D5D98 VcallSlot20(obj, ...): calls the virtual function in the slot at +0x20 of obj's table (word at obj+8):
// {s16 this-adjust at +0x20, function at +0x24}, with obj + adjust as this (a2 = the function, as the game leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D5D98, VcallSlot20, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = g.ld32(obj + 8u);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x20u));
    const uint32_t fn = g.ld32(table + 0x24u);
    setReg(ctx, 6, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
