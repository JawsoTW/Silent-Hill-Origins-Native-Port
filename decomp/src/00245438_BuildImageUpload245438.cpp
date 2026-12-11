// 0x245438 BuildImageUpload245438(width, rows, source, dbp, dbw, bpp, psm, stride) (sends an image to GS memory, one
// DMA reference per row): each row is width * bpp bits (32-bit product), rounded up to quadwords (qwc). The row's
// width in pixels for TRXREG is (qwc << 7) / bpp (64-bit, through __udivdi3). After waiting for packet room
// (0x22E958(10)) it gets a 0x30 * rows + 0x30 byte chain from 0x22F778(that, 0) and waits again. To the packet at
// *(0x6B412C) go, a quadword at a time (the pointer moved after each): a DMA tag 0x50000006 with the chain's
// address above it, the template quadwords at 0x704170 and 0x704140, BITBLTBUF (register 0x50: DBP dbp & 0x3FFF,
// DBW dbw, DPSM and SPSM psm, SBW 10), the template at 0x704150, TRXREG (0x52: rows high, the pixel width low) and the
// template at 0x704160. The chain gets per row: a GIF tag (one A+D register), an IMAGE GIF tag of qwc quadwords, and
// a DMA "ref" tag for qwc quadwords at the source (then source += stride, 32-bit), with a VIF DIRECT of qwc above it;
// then the closing GIF tag, a DMA end tag with register 0xE, and the template at 0x704140. Last, the chain is written
// back from the cache (0x321B90(chain, last quadword + 0x8F)). Returns what that returns.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x245438, BuildImageUpload245438, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0xB0u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    auto sq = [&](uint32_t a, uint64_t lo, uint64_t hi) { st<uint64_t>(rdram, a & ~15u, lo); st<uint64_t>(rdram, (a & ~15u) + 8u, hi); };
    auto copyQ = [&](uint32_t to, uint32_t from) { sq(to, ld<uint64_t>(rdram, from & ~15u), ld<uint64_t>(rdram, (from & ~15u) + 8u)); };

    const uint32_t width = reg(ctx, 4);
    const uint64_t rows = reg64(ctx, 5);
    uint32_t source = reg(ctx, 6);
    const uint32_t dbp = reg(ctx, 7);
    const uint64_t dbw = reg64(ctx, 8);
    const uint32_t bpp = reg(ctx, 9), psm = reg(ctx, 10), stride = reg(ctx, 11);
    const uint64_t qwc = ((((width * bpp) >> 3) + 0xFu) >> 4); // quadwords per row
    // the A+D GIF tag (one register, register list 0xE) each row starts with
    const uint64_t adTagHi = (((0xA000ull << 30) | 0x8000u) << 17);

    setReg64(ctx, 4, qwc << 7);
    setReg64(ctx, 5, bpp);
    call(rdram, ctx, runtime, 0x1F6C28u); // __udivdi3
    const uint32_t pixels = reg(ctx, 2);
    call(rdram, ctx, runtime, 0x22E958u, {10}); // room for the packet
    setReg64(ctx, 4, sext(static_cast<uint32_t>(rows) * 0x30u + 0x30u));
    setReg64(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x22F778u);
    const uint32_t chain = reg(ctx, 2);
    setReg64(ctx, 4, 10);
    call(rdram, ctx, runtime, 0x22E958u);

    const uint32_t tmpl = 0x704140u;
    uint32_t q = g.ld32(0x6B412Cu);
    sq(q, (static_cast<uint64_t>(chain) << 32) | 0x50000006u, 0);
    q += 0x10u;
    g.st32(0x6B412Cu, q);
    copyQ(q, tmpl + 0x30u);
    g.st32(0x6B412Cu, q + 0x10u);
    copyQ(q + 0x10u, tmpl);
    g.st32(0x6B412Cu, q + 0x20u);
    const uint64_t p = psm;
    const uint64_t bitbltbuf = (p << 56) | (dbw << 48) | (static_cast<uint64_t>(dbp & 0x3FFFu) << 32) | (p << 24) | 0xA0000u;
    sq(q + 0x20u, bitbltbuf, 0x50);
    g.st32(0x6B412Cu, q + 0x30u);
    copyQ(q + 0x30u, tmpl + 0x10u);
    g.st32(0x6B412Cu, q + 0x40u);
    sq(q + 0x40u, (static_cast<uint64_t>(static_cast<uint32_t>(rows)) << 32) | pixels, 0x52);
    g.st32(0x6B412Cu, q + 0x50u);
    copyQ(q + 0x50u, tmpl + 0x20u);
    g.st32(0x6B412Cu, q + 0x60u);

    uint32_t at = chain;
    uint64_t row = 0;
    if (rows != 0)
    {
        const uint64_t direct = qwc | 0x50000000u; // VIF DIRECT qwc
        for (; row < rows; ++row)
        {
            sq(at, 0x10000001u, adTagHi);
            sq(at + 0x10u, qwc | (1ull << 59), 0); // IMAGE, qwc quadwords
            sq(at + 0x20u, (static_cast<uint64_t>(source) << 32) | qwc | 0x30000000u, direct << 32); // ref
            source += stride;
            at += 0x30u;
        }
        setReg64(ctx, 9, direct);
        setReg64(ctx, 10, sext(static_cast<uint32_t>(rows) - 1u));
        setReg64(ctx, 11, 0);
    }
    sq(at, 0x10000002u, (((0xA000ull << 29) | 0x8000u) << 18));
    sq(at + 0x10u, (0x8000ull << 45) | 0x8001u, 0xE);
    copyQ(at + 0x20u, tmpl);
    // the write-back sees the registers as the original leaves them
    setReg64(ctx, 6, at + 0x20u);
    setReg64(ctx, 7, 0x700000u);
    setReg64(ctx, 8, row);
    call(rdram, ctx, runtime, 0x321B90u, {chain, at + 0x20u + 0x8Fu});
    ctx->pc = reg(ctx, 31);
}
