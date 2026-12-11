// 0x21D2A0 InitCoefController(cinfo, needFullBuffer): libjpeg jinit_d_coef_controller. A 0x74-byte controller from
// the image pool (+0x1AC) with start_input_pass / start_output_pass. With a full buffer, a virtual block array per
// component (+0xD8, 0x54 each; rows v_samp_factor, three times that when progressive +0xDC), sizes rounded up
// (jround_up 0x2121A0) to the sampling factors, and the multi-scan consume / decompress; otherwise ten block
// pointers into one 0x500-byte block (0x80 apart) and the single-pass ones. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21D2A0, InitCoefController, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), needFull = arg(ctx, 1);
    const Frame frame(ctx, 0xA0);
    const int saves[9][2] = {{16, 0x90}, {20, 0x50}, {21, 0x40}, {17, 0x80}, {18, 0x70},
                             {19, 0x60}, {22, 0x30}, {23, 0x20}, {30, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    // alloc_small(cinfo, JPOOL_IMAGE, 0x74); a0 is still cinfo
    const uint32_t coef = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x74u});
    g.st32(cinfo + 0x1ACu, coef);
    g.st32(coef, 0x21D450u);      // start_input_pass
    g.st32(coef + 8u, 0x21D4A0u); // start_output_pass
    g.st32(coef + 0x70u, 0u);
    const auto roundUp = [&](uint32_t a, uint32_t b) {
        setReg64(ctx, 4, a); // lwu: zero-extended
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x2121A0u, {}); // jround_up
        return reg(ctx, 2);
    };
    if (needFull != 0)
    {
        const uint32_t wholeImage = coef + 0x48u;
        uint32_t comp = g.ld32(cinfo + 0xD8u);
        for (int32_t ci = 0; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci, comp += 0x54u)
        {
            uint32_t accessRows = g.ld32(comp + 0xCu);
            if (g.ld32(cinfo + 0xDCu) != 0) // progressive_mode
                accessRows *= 3u;
            const uint32_t width = roundUp(g.ld32(comp + 0x1Cu), g.ld32(comp + 8u));
            const uint32_t mem = g.ld32(cinfo + 4u);
            const uint32_t height = roundUp(g.ld32(comp + 0x20u), g.ld32(comp + 0xCu));
            // request_virt_barray(cinfo, JPOOL_IMAGE, TRUE, width, height, access rows)
            const uint32_t arr = call(rdram, ctx, runtime, g.ld32(mem + 0x14u), {cinfo, 1u, 1u, width, height, accessRows});
            g.st32(wholeImage + static_cast<uint32_t>(ci) * 4u, arr);
        }
        g.st32(coef + 0x10u, wholeImage);
        g.st32(coef + 4u, 0x21C450u);   // consume_data
        g.st32(coef + 0xCu, 0x21C6C8u); // decompress_data
        return ret(ctx, 0x21C6C8u);
    }
    // alloc_large(cinfo, JPOOL_IMAGE, 10 blocks)
    const uint32_t buffer = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 4u), {cinfo, 1u, 0x500u});
    for (int32_t i = 9; i >= 0; --i)
        g.st32(coef + 0x20u + static_cast<uint32_t>(i) * 4u, buffer + static_cast<uint32_t>(i) * 0x80u);
    g.st32(coef + 4u, 0x21D510u);   // dummy_consume_data
    g.st32(coef + 0xCu, 0x21C120u); // decompress_onepass
    g.st32(coef + 0x10u, 0u);
    ret(ctx, 0x21C120u);
}
