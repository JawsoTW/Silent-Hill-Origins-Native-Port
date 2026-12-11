// 0x31FFD8 __s2b (ptr, s, nd0, nd, y9) (newlib mprec.c s2b): a Bigint big enough for nd digits (Balloc 0x31FDF0 with k such that
// 1 << k >= (nd + 8) / 9) holding y9, then multadd (0x31FED0) b * 10 + digit for digits 9 .. nd0 - 1 of s, skips the
// decimal point, and the rest up to nd; returns b
#include "decomp_d.h"

PS2X_DECOMP(0x31FFD8, __s2b, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptr = arg(ctx, 0), y9 = arg(ctx, 4);
    const int64_t nd0 = static_cast<int64_t>(reg64(ctx, 6)), nd = static_cast<int64_t>(reg64(ctx, 7));
    uint32_t s = arg(ctx, 1);
    const int32_t x = static_cast<int32_t>(divLo(ctx, arg(ctx, 3) + 8, 9));
    int32_t y = 1, k = 0;
    for (; y < x; k++)
        y <<= 1;
    setReg(ctx, 7, static_cast<uint32_t>(y)); // a3 as the game leaves it
    jal(rdram, ctx, runtime, 0x31FDF0u, {ptr, static_cast<uint32_t>(k)});
    uint64_t b = reg64(ctx, 2);
    g.st32(static_cast<uint32_t>(b) + 0x14, y9);
    g.st32(static_cast<uint32_t>(b) + 0x10, 1);
    int64_t i = 9;
    auto multadd = [&](void)
    {
        const uint32_t digit = static_cast<uint32_t>(static_cast<int8_t>(g.ld8(s))) - '0';
        s++;
        setReg(ctx, 4, ptr);
        setReg64(ctx, 5, b);
        setReg(ctx, 6, 10);
        setReg(ctx, 7, digit);
        jal(rdram, ctx, runtime, 0x31FED0u);
        b = reg64(ctx, 2);
    };
    if (nd0 >= 10)
    {
        s += 9;
        do
        {
            i++;
            multadd();
        } while (i < nd0);
        s++; // the decimal point
    }
    else
        s += 10;
    for (; i < nd; i++)
        multadd();
    setReg64(ctx, 2, b);
    retVoid(ctx);
}
