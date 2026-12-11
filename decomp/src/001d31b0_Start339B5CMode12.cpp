// 0x1D31B0 Start339B5CMode12(handler): 0x1F4920(); 0x339B78 = handler; makes the shared object at 0x339B5C when there
// is none (0x1D5C00(0x2023C0(0xA0, 2))); 0x339B60 = 0; frees the buffer at 0x339B70 (0x2022E0) when set; 0x339B68 =
// 0x1D2208, 0x339B74 = 0x20000, 0x339B70 = 0x339B6C = 0; the object's mode (+4) = 12; then its virtual function in slot
// 0x58 of its table (word at obj+8): {s16 this-adjust, function at +0x5C}, as fn(obj + adjust, obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D31B0, Start339B5CMode12, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t handler = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1F4920u);
    const uint32_t had = g.ld32(0x339B5Cu);
    setReg(ctx, 3, had);
    g.st32(0x339B78u, handler);
    if (had == 0)
    {
        call(rdram, ctx, runtime, 0x2023C0u, {0xA0u, 2u});
        setReg64(ctx, 4, reg64(ctx, 2));
        call(rdram, ctx, runtime, 0x1D5C00u);
        g.st32(0x339B5Cu, reg(ctx, 2));
    }
    const uint32_t buf = g.ld32(0x339B70u);
    setReg(ctx, 4, buf);
    g.st32(0x339B60u, 0);
    if (buf != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    const uint32_t old = g.ld32(0x339B5Cu);
    g.st32(0x339B68u, 0x1D2208u);
    g.st32(0x339B74u, 0x20000u);
    g.st32(0x339B70u, 0);
    g.st32(0x339B6Cu, 0);
    g.st32(old + 4u, 0xCu);
    const uint32_t obj = g.ld32(0x339B5Cu);
    setReg(ctx, 8, old);
    setReg(ctx, 5, obj);
    setReg(ctx, 6, 0x340000u);
    setReg(ctx, 7, 0x340000u);
    const uint32_t table = g.ld32(obj + 8u);
    setReg(ctx, 2, table);
    const int16_t adjust = static_cast<int16_t>(g.ld16(table + 0x58u));
    const uint32_t fn = g.ld32(table + 0x58u + 4u);
    setReg(ctx, 3, fn);
    setReg(ctx, 4, obj + static_cast<uint32_t>(static_cast<int32_t>(adjust)));
    call(rdram, ctx, runtime, fn);
    retVoid(ctx);
}
