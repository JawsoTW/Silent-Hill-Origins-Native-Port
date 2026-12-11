// 0x1D6550 VcallSlot78With6F8818(obj, i): calls obj's virtual function in the slot at +0x78 of its table (word at
// obj+8): {s16 this-adjust, function at +0x7C}, as fn(obj + adjust, word i of the table at 0x6F8818); then obj+0 = 0
// and the word at 0x6F8828 = 0. v0 is left as 0x700000 (as the game's code leaves it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D6550, VcallSlot78With6F8818, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 5, g.ld32((arg(ctx, 1) << 2) + 0x6F8818u));
    const uint32_t table = g.ld32(obj + 8u);
    setReg(ctx, 3, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x78u));
    const uint32_t fn = g.ld32(table + 0x7Cu);
    setReg(ctx, 2, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    g.st32(obj, 0);
    g.st32(0x6F8828u, 0);
    ret(ctx, 0x700000u);
}
