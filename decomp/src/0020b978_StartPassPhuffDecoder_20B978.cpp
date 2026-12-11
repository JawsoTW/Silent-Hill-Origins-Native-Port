// 0x20B978 StartPassPhuffDecoder(cinfo): libjpeg jdphuff start_pass_phuff_decoder. Checks the progressive scan's
// Ss / Se / Ah / Al (+0x190..+0x19C; error 0x10), warns (0x73) about coefficient bits (coef_bits +0xA0, 64 ints per
// component) that do not follow on and records Al for the scan's coefficients, picks decode_mcu (DC / AC, first /
// refine), builds the derived Huffman tables (jpeg_make_d_derived_tbl 0x21E2F8) the scan needs, and resets the bit
// reader, EOB run and restart count. Entropy decoder: cinfo +0x1BC.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20B978, StartPassPhuffDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0xB0);
    std::memcpy(mem(rdram, frame.at(0xA0)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x90)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x80)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x70)), &ctx->r[19], 16);
    std::memcpy(mem(rdram, frame.at(0x60)), &ctx->r[20], 16);
    std::memcpy(mem(rdram, frame.at(0x50)), &ctx->r[21], 16);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[22], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[23], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[30], 16);
    st<uint64_t>(rdram, frame.at(0x10), reg64(ctx, 31));
    const auto i32 = [&](uint32_t off) { return static_cast<int32_t>(g.ld32(cinfo + off)); };
    const auto err = [&]() { return g.ld32(cinfo); };
    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);

    const bool isDcBand = i32(0x190) == 0;
    bool bad = false;
    if (isDcBand)
        bad = i32(0x194) != 0;
    else
    {
        if (i32(0x194) < i32(0x190) || !(i32(0x194) < 64))
            bad = true;
        if (i32(0x148) != 1)
            bad = true;
    }
    const int32_t al = i32(0x19C);
    setReg(ctx, 5, static_cast<uint32_t>(al));
    if (i32(0x198) != 0 && al != i32(0x198) - 1)
        bad = true;
    if (!(al < 14))
        bad = true;
    if (bad)
    {
        g.st32(err() + 0x14u, 0x10); // JERR_BAD_PROGRESSION
        g.st32(err() + 0x18u, g.ld32(cinfo + 0x190u));
        g.st32(err() + 0x1Cu, g.ld32(cinfo + 0x194u));
        g.st32(err() + 0x20u, g.ld32(cinfo + 0x198u));
        g.st32(err() + 0x24u, g.ld32(cinfo + 0x19Cu));
        setReg(ctx, 5, err());
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, g.ld32(err()), {}); // error_exit
    }
    const auto warn = [&](uint32_t cindex, uint32_t coefi) {
        g.st32(err() + 0x14u, 0x73); // JWRN_BOGUS_PROGRESSION
        g.st32(err() + 0x18u, cindex);
        g.st32(err() + 0x1Cu, coefi);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, static_cast<uint32_t>(-1));
        call(rdram, ctx, runtime, g.ld32(err() + 4u), {}); // emit_message(cinfo, -1)
    };

    for (int32_t ci = 0; ci < i32(0x148); ++ci)
    {
        const uint32_t cindex = g.ld32(g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u) + 4u);
        const uint32_t coefBits = g.ld32(cinfo + 0xA0u) + (cindex << 8);
        if (!isDcBand && static_cast<int32_t>(g.ld32(coefBits)) < 0)
            warn(cindex, 0);
        for (int32_t coefi = i32(0x190); !(i32(0x194) < coefi); ++coefi)
        {
            const uint32_t at = coefBits + static_cast<uint32_t>(coefi) * 4u;
            const int32_t bits = static_cast<int32_t>(g.ld32(at));
            const int32_t expected = -1 < bits ? bits : 0;
            if (i32(0x198) != expected)
                warn(cindex, static_cast<uint32_t>(coefi));
            g.st32(at, g.ld32(cinfo + 0x19Cu));
        }
    }

    uint32_t method;
    if (i32(0x198) == 0)
        method = isDcBand ? 0x20BCA0u : 0x20BFE0u; // decode_mcu_DC_first / decode_mcu_AC_first
    else
        method = isDcBand ? 0x20C340u : 0x20C518u; // decode_mcu_DC_refine / decode_mcu_AC_refine
    g.st32(entropy + 4u, method);

    for (int32_t ci = 0; ci < i32(0x148); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        if (!isDcBand)
        {
            const uint32_t tbl = g.ld32(comp + 0x18u);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 0u);
            setReg(ctx, 6, tbl);
            setReg(ctx, 7, entropy + 0x38u + (tbl << 2));
            call(rdram, ctx, runtime, 0x21E2F8u, {}); // jpeg_make_d_derived_tbl
            g.st32(entropy + 0x48u, g.ld32(entropy + 0x38u + (tbl << 2))); // ac_derived_tbl
        }
        else if (i32(0x198) == 0)
        {
            const uint32_t tbl = g.ld32(comp + 0x14u);
            setReg64(ctx, 4, cinfo64);
            setReg(ctx, 5, 1u);
            setReg(ctx, 6, tbl);
            setReg(ctx, 7, entropy + 0x38u + (tbl << 2));
            call(rdram, ctx, runtime, 0x21E2F8u, {}); // jpeg_make_d_derived_tbl
        }
        g.st32(entropy + 0x24u + static_cast<uint32_t>(ci) * 4u, 0); // last_dc_val
    }
    g.st32(entropy + 0x18u, 0);
    g.st64(entropy + 0x10u, 0);
    g.st32(entropy + 8u, 0);
    g.st32(entropy + 0x20u, 0);
    const uint32_t restarts = g.ld32(cinfo + 0x114u);
    g.st32(entropy + 0x34u, restarts);
    ret(ctx, restarts);
}
