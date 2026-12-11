// 0x1DD5D8 Call1DB240OnSlot14(obj): if the word at obj + (offset at 0x33E664) + 0x14 is set, 0x1DB240(it). Returns
// obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DD5D8, Call1DB240OnSlot14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    const uint32_t item = g.ld32(static_cast<uint32_t>(obj) + g.ld32(0x33E664u) + 0x14u);
    setReg(ctx, 4, item);
    if (item != 0)
    {
        setReg64(ctx, 2, obj);
        call(rdram, ctx, runtime, 0x1DB240u);
    }
    setReg64(ctx, 2, obj);
    retVoid(ctx);
}
