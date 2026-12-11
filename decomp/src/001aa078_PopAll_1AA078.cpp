// 0x1AA078 PopAll_1AA078(stack): while the count at +0xC8 is not 0, the top entry (entries at +0, top = count - 1)
// gets its method 0x1C (vtable at +0x50) with itself, the word at the count is cleared (when below 50) and the count
// drops; then any words up to a non-zero count are cleared and the count is 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA078, PopAll_1AA078, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t st = arg(ctx, 0);
    if (g.ld32(st + 0xC8u) != 0)
    {
        uint32_t n;
        do
        {
            const uint32_t e = g.ld32(st + (g.ld32(st + 0xC8u) << 2) - 4u);
            const uint32_t vt = g.ld32(e + 0x50u);
            call(rdram, ctx, runtime, g.ld32(vt + 0x1Cu),
                 {e + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + 0x18u)))), e});
            const uint32_t top = g.ld32(st + 0xC8u);
            if (top < 50u)
                g.st32(st + (top << 2), 0);
            n = g.ld32(st + 0xC8u) - 1u;
            g.st32(st + 0xC8u, n);
        } while (n != 0);
        for (uint32_t i = 0; i < g.ld32(st + 0xC8u); ++i)
            g.st32(st + i * 4u, 0);
    }
    setReg(ctx, 4, 0);
    g.st32(st + 0xC8u, 0);
    ret(ctx, 0);
}
