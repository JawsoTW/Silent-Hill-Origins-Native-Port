// 0x21E2F8 MakeDDerivedTbl(cinfo, isDC, tblno, pdtbl): libjpeg jdhuff jpeg_make_d_derived_tbl. Checks the table
// number and that the DC / AC Huffman table exists (JERR_NO_HUFF_TABLE), allocates the 0x620-byte derived table
// when missing, builds the code sizes (figure C.1) and codes (C.2) on the stack, then maxcode / valoffset (64-bit
// here, F.15) and the 8-bit lookahead tables look_nbits / look_sym. A table with too many codes or codes out of
// range raises JERR_BAD_HUFF_TABLE; for a DC table every symbol must be under 16. The register values the game
// leaves before its calls are kept where the error / memset calls see them.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21E2F8, MakeDDerivedTbl, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64), isDC = arg(ctx, 1), tblno = arg(ctx, 2), pdtbl = arg(ctx, 3);
    const Frame frame(ctx, 0x5D0);
    const int saves[9][2] = {{16, 0x5C0}, {17, 0x5B0}, {19, 0x590}, {18, 0x5A0}, {20, 0x580},
                             {21, 0x570}, {22, 0x560}, {23, 0x550}, {30, 0x540}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0x530), reg64(ctx, 31));
    g.st32(frame.at(0x520), isDC);
    const uint32_t huffsize = frame.at(0), huffcode = frame.at(0x110);
    const auto errorExit = [&](uint32_t code, bool setA1) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        if (setA1)
            setReg(ctx, 5, g.ld32(cinfo));
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {});
    };
    const auto noTable = [&]() { // ERREXIT1(cinfo, JERR_NO_HUFF_TABLE, tblno)
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x32u);
        g.st32(g.ld32(cinfo) + 0x18u, tblno);
        setReg(ctx, 5, err);
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {});
    };

    if (tblno >= 4u)
        noTable();
    const uint32_t htbl = g.ld32(cinfo + (isDC != 0 ? 0xB4u : 0xC4u) + tblno * 4u);
    if (htbl == 0)
        noTable();
    if (g.ld32(pdtbl) == 0)
    {
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, 1u);
        setReg(ctx, 6, 0x620u);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {}); // alloc_small(cinfo, JPOOL_IMAGE, 0x620)
        g.st32(pdtbl, static_cast<uint32_t>(reg64(ctx, 2)));
    }
    const uint32_t dtbl = g.ld32(pdtbl);
    g.st32(dtbl + 0x118u, htbl); // pub

    // figure C.1: code sizes
    int32_t p = 0;
    for (int32_t l = 1; l <= 16; ++l)
    {
        const int32_t count = g.ld8(htbl + static_cast<uint32_t>(l));
        if (p + count > 256)
            errorExit(8u, false); // JERR_BAD_HUFF_TABLE
        for (int32_t i = 0; i < count; ++i)
            g.st8(huffsize + static_cast<uint32_t>(p++), static_cast<uint8_t>(l));
    }
    g.st8(huffsize + static_cast<uint32_t>(p), 0u);
    const int32_t numsymbols = p;
    g.st32(frame.at(0x524), static_cast<uint32_t>(numsymbols));

    // figure C.2: the codes
    uint32_t code = 0;
    int32_t si = static_cast<int8_t>(g.ld8(huffsize));
    p = 0;
    if (si != 0)
    {
        do
        {
            setReg(ctx, 5, static_cast<uint32_t>(si));
            while (static_cast<int8_t>(g.ld8(huffsize + static_cast<uint32_t>(p))) == si)
            {
                g.st32(huffcode + static_cast<uint32_t>(p) * 4u, code);
                ++p;
                ++code;
            }
            if (static_cast<int64_t>(static_cast<uint64_t>(code)) >= (static_cast<int64_t>(1) << (static_cast<uint32_t>(si) & 63u)))
                errorExit(8u, false);
            code <<= 1;
            ++si;
        } while (g.ld8(huffsize + static_cast<uint32_t>(p)) != 0);
    }

    // figure F.15: maxcode / valoffset
    p = 0;
    for (uint32_t l = 1; l <= 16; ++l)
    {
        const uint32_t count = g.ld8(htbl + l);
        if (count != 0)
        {
            g.st64(dtbl + 0x90u + l * 8u, static_cast<uint64_t>(static_cast<int64_t>(p)) - g.ld32(huffcode + static_cast<uint32_t>(p) * 4u));
            p += static_cast<int32_t>(count);
            g.st64(dtbl + l * 8u, g.ld32(huffcode + static_cast<uint32_t>(p - 1) * 4u));
        }
        else
            g.st64(dtbl + l * 8u, ~0ull);
    }
    g.st64(dtbl + 0x88u, 0xFFFFFu); // maxcode[17]

    const uint32_t lookNbits = dtbl + 0x11Cu, lookSym = dtbl + 0x51Cu;
    setReg(ctx, 4, lookNbits);
    setReg(ctx, 5, 0u);
    setReg(ctx, 6, 0x400u);
    setReg(ctx, 7, huffcode);
    setReg(ctx, 8, dtbl + 0x88u);
    setReg64(ctx, 9, ~0ull);
    call(rdram, ctx, runtime, 0x3124F4u, {}); // memset(look_nbits, 0, 1024)

    // lookahead tables
    p = 0;
    for (int32_t l = 1; l <= 8; ++l)
    {
        // bits[l] and the symbol are read again each time: a broken table can write over them
        for (int32_t i = 1; g.ld8(htbl + static_cast<uint32_t>(l)) != 0 && i <= static_cast<int32_t>(g.ld8(htbl + static_cast<uint32_t>(l))); ++i, ++p)
        {
            const uint32_t shift = static_cast<uint32_t>(8 - l);
            uint32_t lookbits = g.ld32(huffcode + static_cast<uint32_t>(p) * 4u) << (shift & 31u);
            for (int32_t ctr = 1 << (shift & 31u); ctr > 0; --ctr, ++lookbits)
            {
                g.st32(lookNbits + lookbits * 4u, static_cast<uint32_t>(l));
                g.st8(lookSym + lookbits, g.ld8(htbl + 0x11u + static_cast<uint32_t>(p)));
            }
            setReg(ctx, 4, lookbits);
            setReg(ctx, 5, lookNbits + lookbits * 4u);
            setReg(ctx, 6, 0u);
            setReg(ctx, 7, lookSym);
            setReg(ctx, 8, htbl + 0x11u + static_cast<uint32_t>(p));
            setReg(ctx, 9, shift);
            setReg(ctx, 10, static_cast<uint32_t>(p + 1));
            setReg(ctx, 11, static_cast<uint32_t>(i + 1));
        }
    }

    if (isDC == 0 || numsymbols <= 0)
        return ret(ctx, static_cast<uint32_t>(numsymbols));
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(frame.at(0x524))); ++i)
        if (g.ld8(htbl + 0x11u + static_cast<uint32_t>(i)) >= 16u)
            errorExit(8u, false);
    ret(ctx, 0u);
}
