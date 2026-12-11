// 0x1F54A0 GetValue7Or1D7F70(?, item, ?, out, outB): if item is set: type (item+0x14) 7 -> *out = item+0x18, else
// 0x1D7F70(out, item+0x18, item+0x1C); then if outB is set and the type is 8, *outB = item+0x1C. Returns 8 or that.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F54A0, GetValue7Or1D7F70, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t item = reg64(ctx, 5);
    const uint64_t outB = reg64(ctx, 8);
    const uint64_t out = reg64(ctx, 7);
    const uint32_t p = static_cast<uint32_t>(item);
    if (item == 0)
        return retVoid(ctx);
    if (g.ld32(p + 0x14u) == 7u)
    {
        g.st32(static_cast<uint32_t>(out), g.ld32(p + 0x18u));
    }
    else
    {
        setReg64(ctx, 4, out);
        setReg(ctx, 5, g.ld32(p + 0x18u));
        setReg(ctx, 6, g.ld32(p + 0x1Cu));
        call(rdram, ctx, runtime, 0x1D7F70u);
    }
    setReg(ctx, 2, 8);
    if (outB != 0 && g.ld32(p + 0x14u) == 8u)
    {
        const uint32_t v = g.ld32(p + 0x1Cu);
        setReg(ctx, 2, v);
        g.st32(static_cast<uint32_t>(outB), v);
    }
    retVoid(ctx);
}
