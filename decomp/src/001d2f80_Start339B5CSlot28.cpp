// 0x1D2F80 Start339B5CSlot28(a, b, c, d, e): 0x339B68 = d, 0x339B6C = e, (object at 0x339B5C)+4 = 4; then calls the
// object's virtual function in the slot at +0x28 of its table (word at obj+8): {s16 this-adjust, function at +0x2C},
// as fn(obj + adjust, a, b, c) (t0 = obj, t1 = t3 = 0x340000, t2 = obj as first read, as the game leaves them).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D2F80, Start339B5CSlot28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a = reg64(ctx, 4), b = reg64(ctx, 5), c = reg64(ctx, 6);
    const uint32_t first = g.ld32(0x339B5Cu);
    g.st32(0x339B68u, arg(ctx, 3));
    g.st32(0x339B6Cu, arg(ctx, 4));
    g.st32(first + 4u, 4);
    setReg64(ctx, 7, c);
    setReg64(ctx, 6, b);
    setReg64(ctx, 5, a);
    const uint32_t obj = g.ld32(0x339B5Cu);
    const uint32_t table = g.ld32(obj + 8u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x28u));
    const uint32_t fn = g.ld32(table + 0x2Cu);
    setReg(ctx, 3, fn);
    setReg(ctx, 8, obj);
    setReg(ctx, 9, 0x340000u);
    setReg(ctx, 10, first);
    setReg(ctx, 11, 0x340000u);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
