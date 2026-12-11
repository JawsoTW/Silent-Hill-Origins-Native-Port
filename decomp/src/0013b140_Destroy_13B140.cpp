// 0x13B140 Destroy_13B140(obj, flags): a destructor: the vtables +0x7C = 0x68F048, +0x88 = 0x68EF28, +0xC4 =
// 0x68EEE8, +0x354 = 0x68EED0, +0x74 = 0x68F068, +0x30 = 0x68F328,
// the handles +0x2D9C and +0x2D98 released (func_276428 (0x276428)) and cleared when set, then the base destructor
// func_127D80 (0x127D80)(obj, flags)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13B140, Destroy_13B140, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    const uint32_t first = g.ld32(obj + 0x2D9C);
    g.st32(obj + 0x7C, 0x68F048u);
    g.st32(obj + 0x88, 0x68EF28u);
    g.st32(obj + 0xC4, 0x68EEE8u);
    g.st32(obj + 0x354, 0x68EED0u);
    g.st32(obj + 0x74, 0x68F068u);
    g.st32(obj + 0x30, 0x68F328u);
    setReg(ctx, 6, 0x68EED0u); // a2-t1 still hold vtables (and the first handle) at the first call, as in the game
    setReg(ctx, 7, 0x68F068u);
    setReg(ctx, 8, 0x68F328u);
    setReg(ctx, 9, first);
    if (first != 0)
    {
        call(rdram, ctx, runtime, 0x276428u, {first});
        g.st32(obj + 0x2D9C, 0);
    }
    if (g.ld32(obj + 0x2D98) != 0)
    {
        call(rdram, ctx, runtime, 0x276428u, {g.ld32(obj + 0x2D98)});
        g.st32(obj + 0x2D98, 0);
    }
    call(rdram, ctx, runtime, 0x127D80u, {obj, flags});
    retVoid(ctx);
}
