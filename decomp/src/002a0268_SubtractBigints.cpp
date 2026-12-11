// 0x2A0268 SubtractBigints (ptr, a, b): newlib's mdiff, |a - b| as a new Bigint. Compares them with 0x2A0200 (cmp); equal gives a one-word 0
// from Balloc (0x29F9D0 (ptr, 0)); otherwise the larger one's size class is asked for, its sign (+0xE, halfword) is 1 when b was
// larger, and the words (+0x10 count, +0x14 words) are subtracted 16 bits at a time with borrow, then the top zero words trimmed
#include "decomp_d.h"

PS2X_DECOMP(0x2A0268, SubtractBigints, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t ptr = arg(ctx, 0);
    uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    const int32_t order = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2A0200u, {a, b}));
    if (order == 0)
    {
        jal(rdram, ctx, runtime, 0x29F9D0u, {ptr, 0});
        const uint64_t zero = reg64(ctx, 2);
        const uint32_t c = static_cast<uint32_t>(zero);
        g.st32(c + 0x14, 0);
        g.st32(c + 0x10, 1);
        setReg64(ctx, 2, zero);
        retVoid(ctx);
        return;
    }
    uint16_t negative = 0;
    if (order < 0)
    {
        std::swap(a, b);
        negative = 1;
    }
    jal(rdram, ctx, runtime, 0x29F9D0u, {ptr, g.ld32(a + 4)});
    const uint64_t result = reg64(ctx, 2);
    const uint32_t c = static_cast<uint32_t>(result);
    uint32_t words = g.ld32(a + 0x10);
    g.st16(c + 0xE, negative);
    uint32_t xa = a + 0x14, xb = b + 0x14, xc = c + 0x14;
    const uint32_t xae = xa + words * 4, xbe = xb + g.ld32(b + 0x10) * 4;
    int32_t borrow = 0;
    do
    {
        const uint32_t wa = g.ld32(xa), wb = g.ld32(xb);
        xa += 4;
        xb += 4;
        const int32_t lo = static_cast<int32_t>((wa & 0xFFFF) - (wb & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = lo >> 16;
        const int32_t hi = static_cast<int32_t>((wa >> 16) - (wb >> 16) + static_cast<uint32_t>(borrow));
        borrow = hi >> 16;
        g.st16(xc, static_cast<uint16_t>(lo));
        g.st16(xc + 2, static_cast<uint16_t>(hi));
        xc += 4;
    } while (xb < xbe);
    while (xa < xae)
    {
        const uint32_t wa = g.ld32(xa);
        xa += 4;
        const int32_t lo = static_cast<int32_t>((wa & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = lo >> 16;
        const int32_t hi = static_cast<int32_t>((wa >> 16) + static_cast<uint32_t>(borrow));
        borrow = hi >> 16;
        g.st16(xc, static_cast<uint16_t>(lo));
        g.st16(xc + 2, static_cast<uint16_t>(hi));
        xc += 4;
    }
    while (g.ld32(xc -= 4) == 0) // drop the zero words at the top
        --words;
    g.st32(c + 0x10, words);
    setReg64(ctx, 2, result);
    retVoid(ctx);
}
