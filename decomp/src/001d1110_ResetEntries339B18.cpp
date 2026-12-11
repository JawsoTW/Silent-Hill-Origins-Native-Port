// 0x1D1110 ResetEntries339B18(): for each of the 10 entries (0x12C bytes each) of the table at 0x339B18 (pointer read
// again for each store): word +0x60, byte +0x40 and halves +0x64, +0xA4, +0xE4 = 0; the object at +0x128, when set,
// is released with 0x228388(it); +0x128 = 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D1110, ResetEntries339B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    uint32_t last = 0;
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t off = i * 0x12Cu;
        g.st32(g.ld32(0x339B18u) + off + 0x60u, 0);
        g.st8(g.ld32(0x339B18u) + off + 0x40u, 0);
        g.st16(g.ld32(0x339B18u) + off + 0x64u, 0);
        g.st16(g.ld32(0x339B18u) + off + 0xA4u, 0);
        g.st16(g.ld32(0x339B18u) + off + 0xE4u, 0);
        const uint32_t obj = g.ld32(g.ld32(0x339B18u) + off + 0x128u);
        setReg(ctx, 4, obj);
        if (obj != 0)
            call(rdram, ctx, runtime, 0x228388u);
        last = g.ld32(0x339B18u) + off;
        g.st32(last + 0x128u, 0);
    }
    ret(ctx, last);
}
