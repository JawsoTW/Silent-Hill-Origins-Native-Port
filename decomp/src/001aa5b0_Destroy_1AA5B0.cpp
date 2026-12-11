// 0x1AA5B0 Destroy_1AA5B0(obj, flags): vtable 0x69B5E8 at +0xEC; the array at +0x18 (count at -0x10, 0x30-byte
// elements) is destroyed from the back (0x1A7110(e, 0)) and freed (0x202350); obj itself is freed (0x2022E0) for
// flags bit 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1AA5B0, Destroy_1AA5B0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 0xECu, 0x69B5E8u);
    const uint32_t arr = g.ld32(obj + 0x18u);
    setReg(ctx, 6, arr);
    if (arr != 0)
    {
        const uint32_t n = g.ld32(arr - 0x10u);
        uint32_t e = n * 0x30u + arr;
        setReg(ctx, 3, n);
        setReg(ctx, 4, n * 0x30u);
        if (arr != e)
        {
            do
            {
                e -= 0x30u;
                call(rdram, ctx, runtime, 0x1A7110u, {e, 0});
            } while (g.ld32(obj + 0x18u) != e);
        }
        call(rdram, ctx, runtime, 0x202350u, {g.ld32(obj + 0x18u) - 0x10u});
    }
    setReg(ctx, 2, flags & 1u);
    if (flags & 1u)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
