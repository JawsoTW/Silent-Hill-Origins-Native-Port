// 0x211960 StartPass2Quant(cinfo, isPreScan): libjpeg jquant2 start_pass_2_quant. Any dithering becomes
// Floyd-Steinberg (+0x58 = 2). The pre-scan pass uses prescan_quantize / finish_pass1 (0x211E78 / 0x212048) and
// wants the histogram zeroed; the output pass uses pass2_fs_dither or pass2_no_dither (0x2115F0 / 0x211F20) and
// finish_pass2 (0x212168), checks the colour count (+0x84, errors 0x38 / 0x39), and for dithering clears the
// error rows (allocated once with alloc_large, (width + 2) * 6 bytes) and builds the error limit table once
// (init_error_limit inline, alloc_small 0x7FC bytes). A histogram to zero (32 rows of 0x1000 bytes) is cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x211960, StartPass2Quant, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0), isPreScan = arg(ctx, 1);
    const Frame frame(ctx, 0x50);
    const int saves[4][2] = {{16, 0x40}, {17, 0x30}, {19, 0x10}, {18, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t histogram = g.ld32(quant + 0x18u);
    const auto error1 = [&](uint32_t code, uint32_t parm) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, parm);
        setReg(ctx, 3, code);
        setReg(ctx, 5, g.ld32(cinfo));
        setReg(ctx, 6, parm);
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    if (g.ld32(cinfo + 0x58u) != 0)
        g.st32(cinfo + 0x58u, 2u); // JDITHER_FS
    if (isPreScan != 0)
    {
        g.st32(quant + 4u, 0x211E78u); // prescan_quantize
        g.st32(quant + 8u, 0x212048u); // finish_pass1
        g.st32(quant + 0x1Cu, 1u);     // needs_zeroed
    }
    else
    {
        g.st32(quant + 4u, g.ld32(cinfo + 0x58u) == 2u ? 0x2115F0u : 0x211F20u); // pass2_fs_dither / pass2_no_dither
        g.st32(quant + 8u, 0x212168u); // finish_pass2
        const int32_t colours = static_cast<int32_t>(g.ld32(cinfo + 0x84u));
        if (colours < 1)
            error1(0x38u, 1u); // JERR_QUANT_FEW_COLORS
        if (colours > 0x100)
            error1(0x39u, 0x100u); // JERR_QUANT_MANY_COLORS
        if (g.ld32(cinfo + 0x58u) == 2u)
        {
            const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x70u) + 2u)) * 6;
            ctx->lo = sext(static_cast<uint32_t>(product));
            ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
            const uint32_t size = static_cast<uint32_t>(product);
            if (g.ld32(quant + 0x20u) == 0)
                g.st32(quant + 0x20u, call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u) + 4u), {cinfo, 1u, size})); // alloc_large
            call(rdram, ctx, runtime, 0x212270u, {g.ld32(quant + 0x20u), size}); // ClearBytes_212270
            if (g.ld32(quant + 0x28u) == 0)
            {
                // init_error_limit
                const uint32_t q = g.ld32(cinfo + 0x1CCu);
                const uint32_t table = call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo + 4u)), {cinfo, 1u, 0x7FCu}) + 0x3FCu; // alloc_small
                g.st32(q + 0x28u, table);
                int32_t out = 0, in = 0;
                for (; in < 16; ++in, ++out)
                {
                    g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
                    g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
                }
                for (; in < 48; ++in, out += (in & 1) ? 0 : 1)
                {
                    g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
                    g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
                }
                for (; in <= 0xFF; ++in)
                {
                    g.st32(table + static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(out));
                    g.st32(table - static_cast<uint32_t>(in) * 4u, static_cast<uint32_t>(-out));
                }
            }
            g.st32(quant + 0x24u, 0u); // on_odd_row
        }
    }
    uint32_t v0 = g.ld32(quant + 0x1Cu);
    if (v0 != 0)
    {
        for (uint32_t i = 0; i < 32; ++i)
            v0 = call(rdram, ctx, runtime, 0x212270u, {g.ld32(histogram + i * 4u), 0x1000u}); // ClearBytes_212270
        g.st32(quant + 0x1Cu, 0u);
    }
    ret(ctx, v0);
}
