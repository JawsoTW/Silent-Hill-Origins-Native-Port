// 0x2A1758 BigintQuotientDigit (b, S): newlib's quorem for dtoa: one decimal digit q = b / S (0 when b has fewer words), b -= q * S. q starts as
// b's top word / (S's top word + 1) (the game's divide-by-zero trap when that is 0), the words (+0x10 count, +0x14 words)
// are done 16 bits at a time with carry and borrow, then, while b >= S (0x2A0200 cmp), once more with q + 1; zero top words
// are trimmed. Returns q
#include "decomp_d.h"

PS2X_DECOMP(0x2A1758, BigintQuotientDigit, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x80u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t b = arg(ctx, 0), S = arg(ctx, 1);
    int32_t n = static_cast<int32_t>(g.ld32(S + 0x10));
    if (static_cast<int32_t>(g.ld32(b + 0x10)) < n)
    {
        ret(ctx, 0);
        return;
    }
    --n;
    const uint32_t sx0 = S + 0x14, sxe = sx0 + n * 4, bx0 = b + 0x14;
    uint32_t bxe = bx0 + n * 4;
    const uint32_t top = g.ld32(bxe), divisor = g.ld32(sxe) + 1;
    uint32_t q = divuLo(ctx, top, divisor);
    if (divisor == 0)
        divZeroBreak(rdram, ctx, runtime);
    const auto trim = [&](uint32_t at) { // drop zero top words (b's count becomes n)
        while (bx0 < (at -= 4))
        {
            if (g.ld32(at) != 0)
                break;
            --n;
        }
        g.st32(b + 0x10, n);
    };
    if (q != 0)
    {
        uint32_t carry = 0, sx = sx0, bx = bx0;
        int32_t borrow = 0;
        do
        {
            const uint32_t si = g.ld32(sx), bi = g.ld32(bx);
            sx += 4;
            const uint32_t ys = (si & 0xFFFF) * q + carry;
            const uint32_t z = (si >> 16) * q + (ys >> 16);
            carry = z >> 16;
            const int32_t lo = static_cast<int32_t>((bi & 0xFFFF) - (ys & 0xFFFF) + static_cast<uint32_t>(borrow));
            borrow = lo >> 16;
            const int32_t hi = static_cast<int32_t>((bi >> 16) - (z & 0xFFFF) + static_cast<uint32_t>(borrow));
            borrow = hi >> 16;
            g.st16(bx, static_cast<uint16_t>(lo));
            g.st16(bx + 2, static_cast<uint16_t>(hi));
            bx += 4;
        } while (sxe >= sx);
        if (top == 0) // (the top word as it was before; only possible after the divide trap)
            trim(bxe);
    }
    setReg(ctx, 4, b);
    setReg(ctx, 5, S);
    jal(rdram, ctx, runtime, 0x2A0200u); // cmp
    if (static_cast<int64_t>(reg64(ctx, 2)) < 0)
    {
        ret(ctx, q);
        return;
    }
    ++q;
    uint32_t carry = 0, sx = sx0, bx = bx0;
    int32_t borrow = 0;
    do
    {
        const uint32_t si = g.ld32(sx), bi = g.ld32(bx);
        sx += 4;
        const uint32_t ys = (si & 0xFFFF) + carry;
        const uint32_t z = (si >> 16) + (ys >> 16);
        carry = z >> 16;
        const int32_t lo = static_cast<int32_t>((bi & 0xFFFF) - (ys & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = lo >> 16;
        const int32_t hi = static_cast<int32_t>((bi >> 16) - (z & 0xFFFF) + static_cast<uint32_t>(borrow));
        borrow = hi >> 16;
        g.st16(bx, static_cast<uint16_t>(lo));
        g.st16(bx + 2, static_cast<uint16_t>(hi));
        bx += 4;
    } while (sxe >= sx);
    bxe = bx0 + n * 4;
    if (g.ld32(bxe) == 0)
        trim(bxe);
    ret(ctx, q);
}
