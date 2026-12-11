// 0x29FDD0 BigintMultiply(reent, a, b) (C library dtoa, mult): the product of two Bigints {next, k +4, maxwds +8,
// sign +0xC, wds +0x10, x[] +0x14}, worked in 16-bit halves. The longer one goes first; the result comes from
// 0x29F9D0 Balloc(reent, k + (wds total > maxwds)), is cleared, accumulated row by row, and its length trimmed of
// high zero words.
#include "ps2x_decomp.h"
#include <utility>

PS2X_DECOMP(0x29FDD0, BigintMultiply, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x70); // the game's stack frame: callees see the same stack addresses
    const uint32_t reent = arg(ctx, 0);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);

    if (static_cast<int32_t>(g.ld32(a + 0x10u)) < static_cast<int32_t>(g.ld32(b + 0x10u)))
        std::swap(a, b);
    const int32_t wa = static_cast<int32_t>(g.ld32(a + 0x10u)), wb = static_cast<int32_t>(g.ld32(b + 0x10u));
    int32_t wc = wa + wb;
    const uint32_t k = g.ld32(a + 4u) + (static_cast<int32_t>(g.ld32(a + 8u)) < wc ? 1u : 0u);
    const uint32_t c = call(rdram, ctx, runtime, 0x29F9D0u, {reent, k});

    const uint32_t cx = c + 0x14u, cEnd = cx + static_cast<uint32_t>(wc) * 4u;
    for (uint32_t x = cx; x < cEnd; x += 4u)
        g.st32(x, 0);
    const uint32_t xa = a + 0x14u, xae = xa + static_cast<uint32_t>(wa) * 4u;
    const uint32_t xbStart = b + 0x14u, xbe = xbStart + static_cast<uint32_t>(wb) * 4u;
    uint32_t xc0 = cx;
    for (uint32_t xb = xbStart; xb < xbe; xb += 4u, xc0 += 4u)
    {
        if (const uint32_t y = g.ld32(xb) & 0xFFFFu; y != 0)
        {
            uint32_t x = xa, xc = xc0, carry = 0;
            do
            {
                const uint32_t word = g.ld32(x), sum = g.ld32(xc);
                x += 4u;
                const uint32_t z = (word & 0xFFFFu) * y + (sum & 0xFFFFu) + carry;
                carry = z >> 16;
                g.st16(xc, static_cast<uint16_t>(z));
                const uint32_t z2 = (word >> 16) * y + (sum >> 16) + carry;
                g.st16(xc + 2u, static_cast<uint16_t>(z2));
                carry = z2 >> 16;
                xc += 4u;
            } while (x < xae);
            g.st32(xc, carry);
        }
        if (const uint32_t y = g.ld32(xb) >> 16; y != 0)
        {
            uint32_t x = xa, xc = xc0, carry = 0;
            uint32_t z2 = g.ld32(xc), sum = z2;
            do
            {
                const uint32_t word = g.ld32(x);
                g.st16(xc, static_cast<uint16_t>(z2));
                x += 4u;
                const uint32_t z = (word & 0xFFFFu) * y + (sum >> 16) + carry;
                g.st16(xc + 2u, static_cast<uint16_t>(z));
                carry = z >> 16;
                xc += 4u;
                sum = g.ld32(xc);
                z2 = (word >> 16) * y + (sum & 0xFFFFu) + carry;
                carry = z2 >> 16;
            } while (x < xae);
            g.st32(xc, z2);
        }
    }
    for (uint32_t xc = cx + static_cast<uint32_t>(wc) * 4u; wc > 0;)
    {
        xc -= 4u;
        if (g.ld32(xc) != 0)
            break;
        --wc;
    }
    g.st32(c + 0x10u, static_cast<uint32_t>(wc));
    return ret(ctx, c);
}
