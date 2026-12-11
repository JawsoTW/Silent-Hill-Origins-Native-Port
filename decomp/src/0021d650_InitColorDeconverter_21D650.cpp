// 0x21D650 InitColorDeconverter(cinfo): libjpeg jdcolor jinit_color_deconverter (this build's variant: 4-byte
// RGB, and RGB in only from grayscale or YCbCr). The 0x18-byte converter comes from alloc_small (cinfo +4: +0)
// into cinfo +0x1C8 with start_pass_dcolor (0x21DCE0). The component count (+0x24) must suit the JPEG colour
// space (+0x28; error 0xA). The output colour space (+0x2C) picks the converter method (+4) and output
// components (+0x78), building the YCC tables (0x21D518) where needed; others are error 0x1B. Output components
// (+0x7C) is 1 when quantizing (+0x54). Returns that value.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21D650, InitColorDeconverter, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x30);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[17], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto error = [&](uint32_t code) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        setReg(ctx, 3, code);
        setReg(ctx, 5, err);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    const uint32_t conv = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x18u}); // alloc_small
    g.st32(cinfo + 0x1C8u, conv);
    g.st32(conv, 0x21DCE0u); // start_pass_dcolor

    // the JPEG colour space against the component count
    const uint32_t jcs = g.ld32(cinfo + 0x28u);
    switch (jcs)
    {
    case 1: // JCS_GRAYSCALE
    case 2: // JCS_RGB
    case 3: // JCS_YCbCr
    case 4: // JCS_CMYK
    case 5: // JCS_YCCK
    {
        const uint32_t want = jcs == 1 ? 1u : jcs <= 3 ? 3u : 4u;
        if (g.ld32(cinfo + 0x24u) != want)
            error(0xAu); // JERR_BAD_J_COLORSPACE
        break;
    }
    default:
        if (static_cast<int32_t>(g.ld32(cinfo + 0x24u)) <= 0)
            error(0xAu);
        break;
    }

    const uint32_t outSpace = g.ld32(cinfo + 0x2Cu);
    switch (outSpace)
    {
    case 1: // JCS_GRAYSCALE
    {
        const uint32_t in = g.ld32(cinfo + 0x28u);
        g.st32(cinfo + 0x78u, 1u);
        if (in == 1u || in == 3u)
        {
            g.st32(conv + 4u, 0x21DAB8u); // grayscale_convert
            for (int32_t ci = 1; ci < static_cast<int32_t>(g.ld32(cinfo + 0x24u)); ++ci)
                g.st32(g.ld32(cinfo + 0xD8u) + static_cast<uint32_t>(ci) * 0x54u + 0x30u, 0u); // component_needed
        }
        else
            error(0x1Bu); // JERR_CONVERSION_NOTIMPL
        break;
    }
    case 2: // JCS_RGB
    {
        const uint32_t in = g.ld32(cinfo + 0x28u);
        g.st32(cinfo + 0x78u, 4u);
        if (in == 3u)
        {
            g.st32(conv + 4u, 0x21D8C0u); // ycc_rgb_convert
            call(rdram, ctx, runtime, 0x21D518u, {cinfo}); // BuildYccRgbTable
        }
        else if (in == 1u)
            g.st32(conv + 4u, 0x21DAE8u); // gray_rgb_convert
        else
            error(0x1Bu);
        break;
    }
    case 4: // JCS_CMYK
    {
        const uint32_t in = g.ld32(cinfo + 0x28u);
        g.st32(cinfo + 0x78u, 4u);
        if (in == 5u)
        {
            g.st32(conv + 4u, 0x21DB58u); // ycck_cmyk_convert
            call(rdram, ctx, runtime, 0x21D518u, {cinfo});
        }
        else if (in == 4u)
            g.st32(conv + 4u, 0x21DA20u); // null_convert
        else
            error(0x1Bu);
        break;
    }
    default:
        if (outSpace == g.ld32(cinfo + 0x28u))
        {
            g.st32(cinfo + 0x78u, g.ld32(cinfo + 0x24u));
            g.st32(conv + 4u, 0x21DA20u); // null_convert
        }
        else
            error(0x1Bu);
        break;
    }
    const uint32_t outComponents = g.ld32(cinfo + 0x54u) != 0 ? 1u : g.ld32(cinfo + 0x78u);
    g.st32(cinfo + 0x7Cu, outComponents);
    ret(ctx, outComponents);
}
