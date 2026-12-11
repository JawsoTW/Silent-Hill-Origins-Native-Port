// 0x20AA10 MasterSelection(cinfo): libjpeg jdmaster master_selection, with prepare_range_limit_table and
// use_merged_upsample inline. Works out the output size (0x20A640), builds the sample range-limit table
// (alloc_small 0x580: 256 zeros, 0..255, 384 x 255, 384 zeros, then 0..127 again), checks the row width fits
// (JERR_WIDTH_OVERFLOW), decides on the merged upsampler, picks the colour quantizers (JERR_NOTIMPL for raw data
// with quantizing) and starts them, then the post-processing, colour / upsampling (or merged), IDCT, entropy
// decoder (JERR_ARITH_NOTIMPL for arithmetic coding), coefficient and main controllers; realizes the virtual
// arrays, starts the input pass and, with a progress monitor on a multi-scan single-pass file, sets its counts.
// v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20AA10, MasterSelection, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t cinfo64 = reg64(ctx, 4);
    const uint32_t cinfo = static_cast<uint32_t>(cinfo64);
    const Frame frame(ctx, 0x40);
    const int saves[3][2] = {{16, 0x30}, {17, 0x20}, {18, 0x10}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t master = g.ld32(cinfo + 0x1A4u);
    const auto run = [&](uint32_t fn) { // fn(cinfo)
        setReg64(ctx, 4, cinfo64);
        call(rdram, ctx, runtime, fn, {});
    };
    const auto errorExit = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        setReg64(ctx, 4, cinfo64);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {});
    };
    const auto memset0 = [&](uint32_t p, uint32_t n) {
        setReg(ctx, 4, p);
        setReg(ctx, 5, 0u);
        setReg(ctx, 6, n);
        call(rdram, ctx, runtime, 0x3124F4u, {});
    };
    const auto mul = [&](uint64_t a, uint32_t b) { // muldi3
        setReg64(ctx, 4, a);
        setReg(ctx, 5, b);
        call(rdram, ctx, runtime, 0x1F9390u, {});
        return reg64(ctx, 2);
    };

    run(0x20A640u); // jpeg_calc_output_dimensions

    // prepare_range_limit_table
    setReg64(ctx, 4, cinfo64);
    setReg(ctx, 5, 1u);    // JPOOL_IMAGE
    setReg(ctx, 6, 0x580u);
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {}); // alloc_small
    const uint32_t table = static_cast<uint32_t>(reg64(ctx, 2)) + 0x100u;
    g.st32(cinfo + 0x144u, table); // sample_range_limit
    memset0(table - 0x100u, 0x100u);
    for (int32_t i = 0xFF; i >= 0; --i)
        g.st8(table + static_cast<uint32_t>(i), static_cast<uint8_t>(i));
    for (uint32_t i = 0x80; i < 0x200u; ++i)
        g.st8(table + 0x80u + i, 0xFFu);
    memset0(table + 0x280u, 0x180u);
    const uint32_t from = g.ld32(cinfo + 0x144u);
    for (uint32_t k = 0; k < 0x80u; ++k)
        g.st8(table + 0x400u + k, g.ld8(from + k));
    for (uint32_t r = 0; r < 3u; ++r) // the copy loop leaves the last words in a2 / a3 / t0
        setReg64(ctx, static_cast<int>(6u + r), g.ldu64(from + 0x68u + 8u * r));

    // the output row (width x components) must fit in 32 bits
    const uint64_t width = mul(g.ld32(cinfo + 0x70u), g.ld32(cinfo + 0x78u));
    if ((width & 0xFFFFFFFFull) != width)
        errorExit(0x46u); // JERR_WIDTH_OVERFLOW
    g.st32(master + 0xCu, 0u); // pass_number

    // use_merged_upsample
    bool merged = false;
    const uint32_t comp = g.ld32(cinfo + 0xD8u);
    if (g.ld32(cinfo + 0x4Cu) == 0 && g.ld32(cinfo + 0x12Cu) == 0 && g.ld32(cinfo + 0x28u) == 3u &&
        g.ld32(cinfo + 0x24u) == 3u && g.ld32(cinfo + 0x2Cu) == 2u && g.ld32(cinfo + 0x78u) == 4u &&
        g.ld32(comp + 8u) == 2u && g.ld32(comp + 0x5Cu) == 1u && g.ld32(comp + 0xB0u) == 1u &&
        static_cast<int32_t>(g.ld32(comp + 0xCu)) < 3 && g.ld32(comp + 0x60u) == 1u && g.ld32(comp + 0xB4u) == 1u &&
        g.ld32(comp + 0x24u) == g.ld32(cinfo + 0x13Cu) && g.ld32(comp + 0x78u) == g.ld32(comp + 0x24u) &&
        g.ld32(comp + 0xCCu) == g.ld32(comp + 0x24u))
        merged = true;
    g.st32(master + 0x10u, merged ? 1u : 0u);
    g.st32(master + 0x14u, 0u); // quantizer_1pass
    g.st32(master + 0x18u, 0u); // quantizer_2pass

    if (g.ld32(cinfo + 0x54u) == 0 || g.ld32(cinfo + 0x40u) == 0) // !quantize_colors || !buffered_image
    {
        g.st32(cinfo + 0x64u, 0u); // enable_1pass_quant
        g.st32(cinfo + 0x68u, 0u); // enable_external_quant
        g.st32(cinfo + 0x6Cu, 0u); // enable_2pass_quant
    }
    if (g.ld32(cinfo + 0x54u) != 0) // quantize_colors
    {
        if (g.ld32(cinfo + 0x44u) != 0)
            errorExit(0x2Fu); // JERR_NOTIMPL
        if (g.ld32(cinfo + 0x78u) != 3u)
        {
            g.st32(cinfo + 0x68u, 0u);
            g.st32(cinfo + 0x64u, 1u);
            g.st32(cinfo + 0x6Cu, 0u);
            g.st32(cinfo + 0x88u, 0u); // colormap
        }
        else if (g.ld32(cinfo + 0x88u) != 0)
            g.st32(cinfo + 0x68u, 1u);
        else if (g.ld32(cinfo + 0x5Cu) != 0) // two_pass_quantize
            g.st32(cinfo + 0x6Cu, 1u);
        else
            g.st32(cinfo + 0x64u, 1u);
        if (g.ld32(cinfo + 0x64u) != 0)
        {
            run(0x2100D0u); // jinit_1pass_quantizer
            g.st32(master + 0x14u, g.ld32(cinfo + 0x1CCu));
        }
        if (g.ldu64(cinfo + 0x68u) != 0) // enable_external_quant or enable_2pass_quant
        {
            run(0x211BD0u); // jinit_2pass_quantizer
            g.st32(master + 0x18u, g.ld32(cinfo + 0x1CCu));
        }
    }

    if (g.ld32(cinfo + 0x44u) == 0) // !raw_data_out
    {
        if (g.ld32(master + 0x10u) != 0)
            run(0x20B720u); // jinit_merged_upsampler
        else
        {
            run(0x21D650u); // jinit_color_deconverter
            run(0x20D200u); // jinit_upsampler
        }
        setReg(ctx, 5, g.ld32(cinfo + 0x6Cu));
        run(0x20CB60u); // jinit_d_post_controller(cinfo, enable_2pass_quant)
    }
    run(0x21E088u); // jinit_inverse_dct
    if (g.ld32(cinfo + 0xE0u) != 0)
        errorExit(1u); // JERR_ARITH_NOTIMPL
    else if (g.ld32(cinfo + 0xDCu) != 0)
        run(0x20CA90u); // jinit_phuff_decoder
    else
        run(0x21F7F0u); // jinit_huff_decoder
    const bool multiScan = g.ld32(g.ld32(cinfo + 0x1B4u) + 0x10u) != 0;
    setReg(ctx, 5, multiScan || g.ld32(cinfo + 0x40u) != 0 ? 1u : 0u);
    run(0x21D2A0u); // jinit_d_coef_controller(cinfo, has_multiple_scans || buffered_image)
    if (g.ld32(cinfo + 0x44u) == 0)
    {
        setReg(ctx, 5, 0u);
        run(0x21FF50u); // jinit_d_main_controller(cinfo, FALSE)
    }
    run(g.ld32(g.ld32(cinfo + 4u) + 0x18u));      // mem->realize_virt_arrays
    run(g.ld32(g.ld32(cinfo + 0x1B4u) + 8u)); // inputctl->start_input_pass

    const uint32_t progress = g.ld32(cinfo + 8u);
    if (progress == 0)
        return retVoid(ctx);
    if (g.ld32(cinfo + 0x40u) != 0)
        return ret(ctx, g.ld32(cinfo + 0x40u));
    if (g.ld32(g.ld32(cinfo + 0x1B4u) + 0x10u) == 0)
        return ret(ctx, g.ld32(cinfo + 0x1B4u));
    const uint32_t components = g.ld32(cinfo + 0x24u);
    const uint32_t scans = g.ld32(cinfo + 0xDCu) != 0 ? components * 3u + 2u : components;
    g.st64(g.ld32(cinfo + 8u) + 8u, 0u); // pass_counter
    const uint64_t limit = mul(static_cast<uint64_t>(g.ld32(cinfo + 0x140u)), scans);
    g.st64(progress + 0x10u, limit); // pass_limit = total_iMCU_rows * nscans
    g.st32(g.ld32(cinfo + 8u) + 0x18u, 0u); // completed_passes
    g.st32(g.ld32(cinfo + 8u) + 0x1Cu, g.ld32(cinfo + 0x6Cu) != 0 ? 3u : 2u); // total_passes
    const uint32_t pass = g.ld32(master + 0xCu) + 1u;
    g.st32(master + 0xCu, pass);
    ret(ctx, pass);
}
