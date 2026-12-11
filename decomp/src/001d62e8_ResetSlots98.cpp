// 0x1D62E8 ResetSlots98(obj): obj+0x8C = 0; 0x1D65A8(obj, obj+0x94) and 0x1D65B8(obj, obj+0x98) when set;
// obj+0x90 = 0; clears +0x94 of each of the obj+0x88 records of 0x98 bytes at obj+0x84.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D62E8, ResetSlots98, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t a0 = reg64(ctx, 4);
    const uint32_t o = arg(ctx, 0);
    g.st32(o + 0x8Cu, 0);
    uint32_t x = g.ld32(o + 0x94u);
    if (x != 0)
    {
        setReg(ctx, 5, x);
        call(rdram, ctx, runtime, 0x1D65A8u);
    }
    x = g.ld32(o + 0x98u);
    setReg(ctx, 5, x);
    if (x != 0)
    {
        setReg64(ctx, 4, a0);
        call(rdram, ctx, runtime, 0x1D65B8u);
    }
    int32_t n = static_cast<int32_t>(g.ld32(o + 0x88u));
    g.st32(o + 0x90u, 0);
    if (n <= 0)
        return ret(ctx, static_cast<uint32_t>(n));
    uint32_t off = 0;
    int32_t i = 0;
    do
    {
        const uint32_t b = g.ld32(o + 0x84u);
        ++i;
        g.st32(off + b + 0x94u, 0);
        n = static_cast<int32_t>(g.ld32(o + 0x88u));
        off += 0x98u;
    } while (i < n);
    ret(ctx, 0);
}
