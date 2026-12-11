// 0x211BD0 Init2PassQuantizer(cinfo): libjpeg jquant2 jinit_2pass_quantizer. The 0x2C-byte quantizer comes from
// alloc_small (cinfo +4: +0) into cinfo +0x1CC with start_pass_2_quant / new_color_map_2_quant (0x211960 /
// 0x212170). Needs 3 output components (error 0x2F). The histogram is 32 rows of 0x1000 bytes from alloc_large
// (+4), marked to be zeroed. With two-pass quantizing (+0x6C) the colormap for the wanted colour count (+0x60,
// 8..256, errors 0x38 / 0x39) comes from alloc_sarray (+8). Any dithering becomes Floyd-Steinberg, which gets its
// error rows ((width + 2) * 6 bytes) and the error limit table (init_error_limit inline, alloc_small 0x7FC).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x211BD0, Init2PassQuantizer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x40);
    const int saves[3][2] = {{16, 0x30}, {18, 0x10}, {17, 0x20}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto method = [&](uint32_t slot) { return g.ld32(g.ld32(cinfo + 4u) + slot); };
    const auto error = [&](uint32_t code, bool withParm, uint32_t parm) {
        g.st32(g.ld32(cinfo) + 0x14u, code);
        if (withParm)
        {
            g.st32(g.ld32(cinfo) + 0x18u, parm);
            setReg(ctx, 6, parm);
        }
        setReg(ctx, 3, code);
        setReg(ctx, 5, g.ld32(cinfo));
        call(rdram, ctx, runtime, g.ld32(g.ld32(cinfo)), {cinfo}); // error_exit
    };

    const uint32_t quant = call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x2Cu}); // alloc_small
    g.st32(cinfo + 0x1CCu, quant);
    g.st32(quant, 0x211960u);        // start_pass_2_quant
    g.st32(quant + 0xCu, 0x212170u); // new_color_map_2_quant
    g.st32(quant + 0x20u, 0u);       // fserrors
    g.st32(quant + 0x28u, 0u);       // error_limiter
    if (g.ld32(cinfo + 0x78u) != 3u)
        error(0x2Fu, false, 0u); // JERR_NOTIMPL

    g.st32(quant + 0x18u, call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x80u})); // the histogram's rows
    for (uint32_t i = 0; i < 32; ++i)
    {
        const uint32_t row = call(rdram, ctx, runtime, method(4), {cinfo, 1u, 0x1000u}); // alloc_large
        g.st32(g.ld32(quant + 0x18u) + i * 4u, row);
    }
    g.st32(quant + 0x1Cu, 1u); // needs_zeroed

    if (g.ld32(cinfo + 0x6Cu) != 0) // enable_2pass_quant
    {
        const int32_t desired = static_cast<int32_t>(g.ld32(cinfo + 0x60u));
        if (desired < 8)
            error(0x38u, true, 8u); // JERR_QUANT_FEW_COLORS
        if (desired > 0x100)
            error(0x39u, true, 0x100u); // JERR_QUANT_MANY_COLORS
        g.st32(quant + 0x10u, call(rdram, ctx, runtime, method(8), {cinfo, 1u, static_cast<uint32_t>(desired), 3u})); // alloc_sarray
        g.st32(quant + 0x14u, static_cast<uint32_t>(desired));
    }
    else
        g.st32(quant + 0x10u, 0u);

    if (g.ld32(cinfo + 0x58u) != 0)
        g.st32(cinfo + 0x58u, 2u); // JDITHER_FS
    if (g.ld32(cinfo + 0x58u) != 2u)
    {
        ret(ctx, 2u);
        return;
    }
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(g.ld32(cinfo + 0x70u) + 2u)) * 6;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    g.st32(quant + 0x20u, call(rdram, ctx, runtime, method(4), {cinfo, 1u, static_cast<uint32_t>(product)})); // fserrors

    // init_error_limit
    const uint32_t q = g.ld32(cinfo + 0x1CCu);
    const uint32_t table = call(rdram, ctx, runtime, method(0), {cinfo, 1u, 0x7FCu}) + 0x3FCu;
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
    ret(ctx, 0u);
}
