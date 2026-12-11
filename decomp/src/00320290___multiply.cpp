// 0x320290 __multiply (ptr, a, b) (newlib dtoa): a * b as a new Bigint (Balloc 0x31FDF0, one size up when a's maxwds is too small); the
// longer number is a; the product is built from 16-bit halves of b's words, each times all of a with the carry kept;
// the leading zero words are dropped from the count; returns it
#include "decomp_d.h"

PS2X_DECOMP(0x320290, __multiply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x80);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    if (static_cast<int32_t>(g.ld32(a + 0x10)) < static_cast<int32_t>(g.ld32(b + 0x10)))
    {
        const uint32_t t = a;
        a = b;
        b = t;
    }
    const uint32_t wa = g.ld32(a + 0x10), wb = g.ld32(b + 0x10);
    int32_t wc = static_cast<int32_t>(wa + wb);
    const uint32_t k = g.ld32(a + 4) + (static_cast<int32_t>(g.ld32(a + 8)) < wc ? 1u : 0u);
    setReg(ctx, 5, k);
    jal(rdram, ctx, runtime, 0x31FDF0u);
    const uint64_t c64 = reg64(ctx, 2);
    const uint32_t c = static_cast<uint32_t>(c64);
    const uint32_t xc0 = c + 0x14, xa0 = a + 0x14, xae = xa0 + wa * 4;
    for (uint32_t x = xc0; x < xc0 + static_cast<uint32_t>(wc) * 4; x += 4)
        g.st32(x, 0);
    const uint32_t xbe = b + 0x14 + wb * 4;
    for (uint32_t xb = b + 0x14, xcStart = xc0; xb < xbe; xb += 4, xcStart += 4)
    {
        uint32_t y = g.ld16(xb);
        if (y != 0)
        {
            uint32_t x = xa0, xc = xcStart, carry = 0;
            do
            {
                const uint32_t wx = g.ld32(x), wcw = g.ld32(xc);
                x += 4;
                const uint32_t z = (wx & 0xFFFF) * y + (wcw & 0xFFFF) + carry;
                carry = z >> 16;
                g.st16(xc, static_cast<uint16_t>(z));
                const uint32_t z2 = (wx >> 16) * y + (wcw >> 16) + carry;
                g.st16(xc + 2, static_cast<uint16_t>(z2));
                carry = z2 >> 16;
                xc += 4;
            } while (x < xae);
            g.st32(xc, carry);
        }
        y = g.ld16(xb + 2);
        if (y != 0)
        {
            uint32_t x = xa0, xc = xcStart, carry = 0;
            uint32_t z2 = g.ld32(xc);
            do
            {
                const uint32_t z = g.ld16(x) * y + g.ld16(xc + 2) + carry;
                g.st16(xc, static_cast<uint16_t>(z2));
                g.st16(xc + 2, static_cast<uint16_t>(z));
                carry = z >> 16;
                xc += 4;
                z2 = g.ld16(x + 2) * y + g.ld16(xc) + carry;
                x += 4;
                carry = z2 >> 16;
            } while (x < xae);
            g.st32(xc, z2);
        }
    }
    uint32_t xc = xc0 + static_cast<uint32_t>(wc) * 4;
    while (wc > 0)
    {
        xc -= 4;
        if (g.ld32(xc) != 0)
            break;
        --wc;
    }
    g.st32(c + 0x10, static_cast<uint32_t>(wc));
    setReg64(ctx, 2, c64);
    retVoid(ctx);
}
