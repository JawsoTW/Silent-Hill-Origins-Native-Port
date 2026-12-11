// 0x20AEE8 PrepareForOutputPass(cinfo): libjpeg jdmaster prepare_for_output_pass. After a dummy pass, the
// quantizer's final pass with the post / main controllers cranking (2). Otherwise picks the 2-pass (+0x18, a
// dummy pass first) or 1-pass (+0x14) quantizer when colours are quantized without a colormap (neither enabled is
// error 0x2E, JERR_MODE_CHANGE), starts the IDCT and coefficient output, and unless raw data out the colour
// converter (not with merged upsampling), upsampler, quantizer and the post / main controllers. The progress
// monitor gets the pass counts. Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20AEE8, PrepareForOutputPass, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t master = g.ld32(cinfo + 0x1A4u);
    const auto method = [&](uint32_t objOff, uint32_t slot) { return g.ld32(g.ld32(cinfo + objOff) + slot); };
    const auto startPost = [&](uint32_t mode) { // post->start_pass: the game has the controller in a2
        setReg(ctx, 6, g.ld32(cinfo + 0x1B0u));
        call(rdram, ctx, runtime, method(0x1B0u, 0), {cinfo, mode});
    };
    if (g.ld32(master + 8u) != 0) // is_dummy_pass
    {
        g.st32(master + 8u, 0u);
        call(rdram, ctx, runtime, method(0x1CCu, 0), {cinfo, 0u}); // cquantize->start_pass(FALSE)
        startPost(2u); // JBUF_CRANK_DEST
        call(rdram, ctx, runtime, method(0x1A8u, 0), {cinfo, 2u}); // main->start_pass
    }
    else
    {
        if (g.ld32(cinfo + 0x54u) != 0 && g.ld32(cinfo + 0x88u) == 0) // quantize_colors, no colormap
        {
            if (g.ld32(cinfo + 0x5Cu) != 0 && g.ld32(cinfo + 0x6Cu) != 0) // two_pass_quantize, enable_2pass_quant
            {
                g.st32(cinfo + 0x1CCu, g.ld32(master + 0x18u));
                g.st32(master + 8u, 1u);
            }
            else if (g.ld32(cinfo + 0x64u) != 0) // enable_1pass_quant
                g.st32(cinfo + 0x1CCu, g.ld32(master + 0x14u));
            else
            {
                const uint32_t err = g.ld32(cinfo);
                g.st32(err + 0x14u, 0x2Eu); // JERR_MODE_CHANGE
                call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
            }
        }
        call(rdram, ctx, runtime, method(0x1C0u, 0), {cinfo});  // idct->start_pass
        call(rdram, ctx, runtime, method(0x1ACu, 8u), {cinfo}); // coef->start_output_pass
        if (g.ld32(cinfo + 0x44u) == 0) // not raw_data_out
        {
            if (g.ld32(master + 0x10u) == 0) // not using_merged_upsample
                call(rdram, ctx, runtime, method(0x1C8u, 0), {cinfo}); // cconvert->start_pass
            call(rdram, ctx, runtime, method(0x1C4u, 0), {cinfo});     // upsample->start_pass
            if (g.ld32(cinfo + 0x54u) != 0)
                call(rdram, ctx, runtime, method(0x1CCu, 0), {cinfo, g.ld32(master + 8u)}); // cquantize->start_pass
            startPost(g.ld32(master + 8u) != 0 ? 3u : 0u); // JBUF_SAVE_AND_PASS / JBUF_PASS_THRU
            call(rdram, ctx, runtime, method(0x1A8u, 0), {cinfo, 0u}); // main->start_pass
        }
    }

    const uint32_t progress = g.ld32(cinfo + 8u);
    if (progress == 0)
        return ret(ctx, 0u);
    g.st32(progress + 0x18u, g.ld32(master + 0xCu)); // completed_passes = pass_number
    uint32_t total = g.ld32(master + 0xCu) + (g.ld32(master + 8u) != 0 ? 2u : 1u);
    g.st32(g.ld32(cinfo + 8u) + 0x1Cu, total);
    if (g.ld32(cinfo + 0x40u) == 0) // not buffered_image
        return ret(ctx, total);
    const uint32_t inputctl = g.ld32(cinfo + 0x1B4u);
    if (g.ld32(inputctl + 0x14u) != 0) // eoi_reached
        return ret(ctx, inputctl);
    const uint32_t p = g.ld32(cinfo + 8u);
    total = g.ld32(p + 0x1Cu) + (g.ld32(cinfo + 0x6Cu) != 0 ? 2u : 1u);
    g.st32(p + 0x1Cu, total);
    ret(ctx, total);
}
