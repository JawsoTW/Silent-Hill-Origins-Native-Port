// 0x20FF10 StartPass1Quant(cinfo, isPreScan): libjpeg jquant1 start_pass_1_quant. Hands the colormap (+0x88) and
// its size (+0x84) to the decompressor and picks color_quantize(3) for no dithering, quantize(3)_ord_dither for
// ordered dithering (making the padded colour index and the dither tables when missing), or quantize_fs_dither for
// Floyd-Steinberg (error rows of (output_width + 2) shorts per component, made when missing, then cleared). Any
// other mode is error 0x30 (JERR_NOT_COMPILED). Returns what the game leaves in v0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x20FF10, StartPass1Quant, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const int saves[5][2] = {{17, 0x40}, {16, 0x50}, {18, 0x30}, {20, 0x10}, {19, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t cq = g.ld32(cinfo + 0x1CCu);
    const uint32_t mode = g.ld32(cinfo + 0x58u); // dither_mode
    g.st32(cinfo + 0x88u, g.ld32(cq + 0x10u)); // colormap
    g.st32(cinfo + 0x84u, g.ld32(cq + 0x14u)); // actual_number_of_colors
    const bool three = g.ld32(cinfo + 0x78u) == 3u;
    if (mode == 0) // JDITHER_NONE
    {
        const uint32_t fn = three ? 0x2102E0u : 0x210230u; // color_quantize3 / color_quantize
        g.st32(cq + 4u, fn);
        return ret(ctx, fn);
    }
    if (mode == 1) // JDITHER_ORDERED
    {
        g.st32(cq + 4u, three ? 0x2104E8u : 0x210390u); // quantize3_ord_dither / quantize_ord_dither
        g.st32(cq + 0x30u, 0u); // row_index
        setReg(ctx, 5, mode);
        if (g.ld32(cq + 0x1Cu) == 0) // is_padded
            call(rdram, ctx, runtime, 0x20F8B8u, {cinfo}); // create_colorindex
        const uint32_t odither = g.ld32(cq + 0x34u);
        if (odither != 0)
            return ret(ctx, odither);
        call(rdram, ctx, runtime, 0x20FAF8u, {cinfo}); // create_odither_tables
        return retVoid(ctx);
    }
    if (mode == 2) // JDITHER_FS
    {
        g.st32(cq + 0x54u, 0u); // on_odd_row
        g.st32(cq + 4u, 0x20FCE8u); // quantize_fs_dither
        if (g.ld32(cq + 0x44u) == 0)
        {
            const uint32_t size = (g.ld32(cinfo + 0x70u) + 2u) * 2u;
            const uint32_t errs = g.ld32(cinfo + 0x1CCu) + 0x44u;
            for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i)
                g.st32(errs + static_cast<uint32_t>(i) * 4u,
                       call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 4u), {cinfo, 1u, size})); // alloc_large
        }
        const uint32_t width2 = g.ld32(cinfo + 0x70u) + 2u;
        if (static_cast<int32_t>(g.ld32(cinfo + 0x78u)) <= 0)
            return ret(ctx, width2);
        for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i)
            call(rdram, ctx, runtime, 0x212270u, {g.ld32(cq + 0x44u + static_cast<uint32_t>(i) * 4u), width2 * 2u}); // jzero_far
        return ret(ctx, 0u);
    }
    const uint32_t err = g.ld32(cinfo);
    g.st32(err + 0x14u, 0x30u); // JERR_NOT_COMPILED
    call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo, err}); // error_exit
    retVoid(ctx);
}
