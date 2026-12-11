// 0x1E05B0 FreeSlot33E6D4Parts(obj): in the slot at obj + (word at 0x33E6D4, read again each time): if its word at
// +0x10 is set, the function in the word at 0x7310D4 (RwEngineInstance) is called with it; if its word at +0xC is
// set, 0x276428(it) and that word = 0. Returns obj (whole register).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E05B0, FreeSlot33E6D4Parts, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = static_cast<uint32_t>(obj64);
    const uint32_t a = g.ld32(obj + g.ld32(0x33E6D4u) + 0x10u);
    setReg(ctx, 4, a);
    if (a != 0)
    {
        const uint32_t fn = g.ld32(0x7310D4u);
        setReg(ctx, 2, fn);
        call(rdram, ctx, runtime, fn);
    }
    const uint32_t b = g.ld32(obj + g.ld32(0x33E6D4u) + 0xCu);
    setReg(ctx, 4, b);
    if (b != 0)
    {
        call(rdram, ctx, runtime, 0x276428u);
        g.st32(obj + g.ld32(0x33E6D4u) + 0xCu, 0);
    }
    setReg64(ctx, 2, obj64);
    retVoid(ctx);
}
