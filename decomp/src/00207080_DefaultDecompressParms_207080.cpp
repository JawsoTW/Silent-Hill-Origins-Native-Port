// 0x207080 DefaultDecompressParms(cinfo): libjpeg jdapimin default_decompress_parms. Guesses the colour space
// (+0x24 in, +0x28 the source's, +0x2C output): grayscale stays; 3 components are YCbCr with a JFIF marker, else per
// an Adobe marker's transform (0 RGB, 1 YCbCr, other warns 0x72 and takes YCbCr), else by the component ids (1 2 3
// YCbCr, R G B RGB, other traces 0x6F and takes YCbCr), out RGB; 4 are CMYK or YCCK by the Adobe transform (0
// CMYK, 2 YCCK, other warns 0x72 and takes YCCK), out CMYK; anything else unknown. Then the usual defaults (scale
// 1/1, gamma 1.0, fancy upsampling, block smoothing, Floyd-Steinberg, 256 colours, no quantizing). Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x207080, DefaultDecompressParms, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x20);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[16], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto emit = [&](int32_t level) { // emit_message(cinfo, level), the error manager +4
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo) + 4u), {cinfo, static_cast<uint32_t>(level)});
    };
    const auto warnTransform = [&]() { // JWRN_ADOBE_XFORM with the transform
        g.st32(g.ld32(cinfo) + 0x14u, 0x72u);
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x18u, g.ld8(cinfo + 0x128u));
        setReg(ctx, 6, err);
        emit(-1);
    };
    const int32_t cs = static_cast<int32_t>(g.ld32(cinfo + 0x24u));
    uint32_t in = 0, out = 0;
    if (cs == 1) // JCS_GRAYSCALE
        in = out = 1u;
    else if (cs == 3) // three components
    {
        out = 2u; // JCS_RGB
        if (g.ld32(cinfo + 0x118u) != 0) // saw_JFIF_marker
            in = 3u;
        else if (g.ld32(cinfo + 0x124u) != 0) // saw_Adobe_marker
        {
            const uint32_t transform = g.ld8(cinfo + 0x128u);
            if (transform == 0)
                in = 2u;
            else if (transform == 1)
                in = 3u;
            else
            {
                warnTransform();
                in = 3u;
            }
        }
        else
        {
            const uint32_t comps = g.ld32(cinfo + 0xD8u);
            const uint32_t id0 = g.ld32(comps), id2 = g.ld32(comps + 0xA8u), id1 = g.ld32(comps + 0x54u);
            if (id0 == 1u && id1 == 2u && id2 == 3u)
                in = 3u;
            else if (id0 == 'R' && id1 == 'G' && id2 == 'B')
                in = 2u;
            else
            {
                const uint32_t err = g.ld32(cinfo);
                g.st32(err + 0x18u, id0);
                g.st32(err + 0x20u, id2);
                g.st32(err + 0x1Cu, id1);
                g.st32(g.ld32(cinfo) + 0x14u, 0x6Fu); // JTRC_UNKNOWN_IDS
                setReg(ctx, 6, 0x6Fu);
                setReg(ctx, 7, id0);
                setReg(ctx, 8, id1);
                setReg(ctx, 9, id2);
                emit(1);
                in = 3u;
            }
        }
    }
    else if (cs == 4) // four components
    {
        out = 4u; // JCS_CMYK
        if (g.ld32(cinfo + 0x124u) == 0)
            in = 4u;
        else
        {
            const uint32_t transform = g.ld8(cinfo + 0x128u);
            if (transform == 0)
                in = 4u;
            else if (transform == 2)
                in = 5u; // JCS_YCCK
            else
            {
                warnTransform();
                in = 5u;
            }
        }
    }
    g.st32(cinfo + 0x28u, in);
    g.st32(cinfo + 0x2Cu, out);

    g.st64(cinfo + 0x38u, 0x3FF0000000000000ull); // output_gamma 1.0
    g.st32(cinfo + 0x58u, 2u);    // dither_mode JDITHER_FS
    g.st32(cinfo + 0x5Cu, 1u);    // two_pass_quantize
    g.st32(cinfo + 0x60u, 256u);  // desired_number_of_colors
    g.st32(cinfo + 0x6Cu, 0u);    // enable_2pass_quant
    g.st32(cinfo + 0x30u, 1u);    // scale_num
    g.st32(cinfo + 0x34u, 1u);    // scale_denom
    g.st32(cinfo + 0x40u, 0u);    // buffered_image
    g.st32(cinfo + 0x44u, 0u);    // raw_data_out
    g.st32(cinfo + 0x48u, 0u);    // dct_method
    g.st32(cinfo + 0x4Cu, 1u);    // do_fancy_upsampling
    g.st32(cinfo + 0x50u, 1u);    // do_block_smoothing
    g.st32(cinfo + 0x54u, 0u);    // quantize_colors
    g.st32(cinfo + 0x88u, 0u);    // colormap
    g.st32(cinfo + 0x64u, 0u);    // enable_1pass_quant
    g.st32(cinfo + 0x68u, 0u);    // enable_external_quant
    ret(ctx, 1u);
}
