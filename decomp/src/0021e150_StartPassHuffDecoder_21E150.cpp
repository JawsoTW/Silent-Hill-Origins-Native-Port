// 0x21E150 StartPassHuffDecoder(cinfo): libjpeg jdhuff start_pass_huff_decoder. Anything but a plain sequential
// scan (Ss 0, Se 63 as one 64-bit compare at +0x190, Ah / Al 0 at +0x198) is warning 0x7A. Each scan component
// (+0x148 of them at +0x14C) gets its DC and AC derived tables (0x21E2F8 jpeg_make_d_derived_tbl into the entropy
// decoder +0x1BC's +0x34 / +0x44 slots) and its last DC value cleared (+0x20); each MCU block (+0x164, membership
// +0x168) gets its current tables (+0x54 / +0x7C) and whether its DC / AC are needed (+0xA4 / +0xCC). The bit
// reader is emptied and restarts_to_go (+0x30) set from restart_interval (+0x114), which is returned.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21E150, StartPassHuffDecoder, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x70);
    const int saves[6][2] = {{18, 0x40}, {16, 0x60}, {17, 0x50}, {19, 0x30}, {20, 0x20}, {21, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t entropy = g.ld32(cinfo + 0x1BCu);
    if (g.ld64(cinfo + 0x190u) != (0x3Full << 32) || g.ld64(cinfo + 0x198u) != 0)
    {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, 0x7Au); // JWRN_NOT_SEQUENTIAL
        const uint32_t e = g.ld32(cinfo);
        const uint32_t fn = g.ld32(e + 4u);
        setReg(ctx, 2, e);
        setReg(ctx, 3, fn);
        setReg(ctx, 6, err);
        call(rdram, ctx, runtime, fn, {cinfo, 0xFFFFFFFFu}); // emit_message(cinfo, -1)
    }
    for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x148u)); ++ci)
    {
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + static_cast<uint32_t>(ci) * 4u);
        const uint32_t dc = g.ld32(comp + 0x14u), ac = g.ld32(comp + 0x18u);
        call(rdram, ctx, runtime, 0x21E2F8u, {cinfo, 1u, dc, entropy + 0x34u + dc * 4u}); // jpeg_make_d_derived_tbl
        call(rdram, ctx, runtime, 0x21E2F8u, {cinfo, 0u, ac, entropy + 0x44u + ac * 4u});
        g.st32(entropy + 0x20u + static_cast<uint32_t>(ci) * 4u, 0u); // last_dc_val
    }
    for (int32_t b = 0; b < static_cast<int32_t>(g.ld32(cinfo + 0x164u)); ++b)
    {
        const uint32_t k = static_cast<uint32_t>(b) * 4u;
        const uint32_t ci = g.ld32(cinfo + 0x168u + k);
        const uint32_t comp = g.ld32(cinfo + 0x14Cu + ci * 4u);
        g.st32(entropy + 0x54u + k, g.ld32(entropy + 0x34u + g.ld32(comp + 0x14u) * 4u));
        g.st32(entropy + 0x7Cu + k, g.ld32(entropy + 0x44u + g.ld32(comp + 0x18u) * 4u));
        if (g.ld32(comp + 0x30u) != 0) // component_needed
        {
            g.st32(entropy + 0xA4u + k, 1u);
            g.st32(entropy + 0xCCu + k, static_cast<int32_t>(g.ld32(comp + 0x24u)) < 2 ? 0u : 1u);
        }
        else
        {
            g.st32(entropy + 0xCCu + k, 0u);
            g.st32(entropy + 0xA4u + k, 0u);
        }
    }
    g.st32(entropy + 0x18u, 0u);
    g.st64(entropy + 0x10u, 0u);
    g.st32(entropy + 8u, 0u);
    const uint32_t interval = g.ld32(cinfo + 0x114u);
    g.st32(entropy + 0x30u, interval);
    ret(ctx, interval);
}
