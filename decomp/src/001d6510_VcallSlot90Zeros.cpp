// 0x1D6510 VcallSlot90Zeros(obj): calls the virtual function in the slot at +0x90 of obj's table (word at obj+8):
// {s16 this-adjust, function at +0x94}, with this = obj + adjust and a1-a3, t0, t1 = 0 (t2 = the table).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6510, VcallSlot90Zeros, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t table = g.ld32(obj + 8u);
    for (int r = 5; r <= 9; ++r)
        setReg(ctx, r, 0);
    setReg(ctx, 10, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x90u));
    const uint32_t fn = g.ld32(table + 0x94u);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
