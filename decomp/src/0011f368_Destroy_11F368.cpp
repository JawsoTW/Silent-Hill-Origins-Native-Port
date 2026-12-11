// 0x11F368 Destroy_11F368(obj, flags): a destructor: the vtables +0x7C = 0x68B7F8, +0x88 = 0x68B6D8, +0xC4 =
// 0x68B698, +0x354 = 0x68B680, +0x74 = 0x68B818, +0x30 = 0x68BAD8,
// the handle +0x2DAC released when set (func_164248 (0x164248)(*0x338668, it) when +0x2DB0 is set, else func_165AF8
// (0x165AF8)(*0x338668, it)) and cleared, then the base destructor func_127D80 (0x127D80)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11F368, Destroy_11F368, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t h = g.ld32(obj + 0x2DAC);
    g.st32(obj + 0x7C, 0x68B7F8u);
    g.st32(obj + 0x88, 0x68B6D8u);
    g.st32(obj + 0xC4, 0x68B698u);
    g.st32(obj + 0x354, 0x68B680u);
    g.st32(obj + 0x74, 0x68B818u);
    g.st32(obj + 0x30, 0x68BAD8u);
    setReg(ctx, 6, 0x68B680u); // a2-t1 still hold vtables (and the handle) at the call, as in the game
    setReg(ctx, 7, 0x68B818u);
    setReg(ctx, 8, 0x68BAD8u);
    setReg(ctx, 9, h);
    if (h != 0)
    {
        const uint32_t fn = g.ld32(obj + 0x2DB0) != 0 ? 0x164248u : 0x165AF8u;
        call(rdram, ctx, runtime, fn, {g.ld32(0x338668u), h});
        g.st32(obj + 0x2DAC, 0);
    }
    call(rdram, ctx, runtime, 0x127D80u, {obj, flags});
    retVoid(ctx);
}
