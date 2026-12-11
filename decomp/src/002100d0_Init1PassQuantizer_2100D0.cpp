// 0x2100D0 Init1PassQuantizer(cinfo): libjpeg jinit_1pass_quantizer. The 0x58-byte quantizer (alloc_small, at
// +0x1CC) gets start_pass 0x20FF10, finish_pass 0x210638 and new_color_map 0x210640, no ordered dither / FS error
// tables yet. More than 4 components is error 0x37 (4), more than 256 colours error 0x39 (256). The colour map and
// index are made (0x20F668, 0x20F8B8); for Floyd-Steinberg dithering (+0x58 == 2) each component gets an error row
// of (width + 2) * 2 bytes (alloc_large). Returns what the game leaves in v0 (2 without FS, else 0, or width + 2
// with no components).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2100D0, Init1PassQuantizer, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x50);
    std::memcpy(mem(rdram, frame.at(0x40)), &ctx->r[16], 16);
    std::memcpy(mem(rdram, frame.at(0x30)), &ctx->r[17], 16);
    std::memcpy(mem(rdram, frame.at(0x20)), &ctx->r[18], 16);
    std::memcpy(mem(rdram, frame.at(0x10)), &ctx->r[19], 16);
    st<uint64_t>(rdram, frame.at(0), reg64(ctx, 31));

    const auto alloc = [&](uint32_t slot, uint32_t size) {
        const uint32_t m = g.ld32(cinfo + 4u);
        const uint32_t fn = g.ld32(m + slot);
        setReg(ctx, 3, m);
        return call(rdram, ctx, runtime, fn, {cinfo, 1u, size});
    };
    const auto error = [&](uint32_t code, uint32_t param) {
        const uint32_t err = g.ld32(cinfo);
        g.st32(err + 0x14u, code);
        g.st32(g.ld32(cinfo) + 0x18u, param);
        const uint32_t e = g.ld32(cinfo);
        setReg(ctx, 3, e);
        setReg(ctx, 5, err);
        setReg(ctx, 6, param);
        call(rdram, ctx, runtime, g.ld32(e), {cinfo});
    };

    const uint32_t quant = alloc(0u, 0x58u); // alloc_small
    g.st32(cinfo + 0x1CCu, quant);
    g.st32(quant, 0x20FF10u);       // start_pass_1_quant
    g.st32(quant + 8u, 0x210638u);  // finish_pass_1_quant
    g.st32(quant + 0xCu, 0x210640u); // new_color_map_1_quant
    g.st32(quant + 0x34u, 0u);
    g.st32(quant + 0x44u, 0u);
    if (!(static_cast<int32_t>(g.ld32(cinfo + 0x78u)) < 5))
        error(0x37u, 4u); // JERR_QUANT_COMPONENTS
    if (!(static_cast<int32_t>(g.ld32(cinfo + 0x60u)) < 0x101))
        error(0x39u, 0x100u); // JERR_QUANT_MANY_COLORS
    call(rdram, ctx, runtime, 0x20F668u, {cinfo}); // create_colormap
    call(rdram, ctx, runtime, 0x20F8B8u, {cinfo}); // create_colorindex
    if (g.ld32(cinfo + 0x58u) != 2u)
    {
        ret(ctx, 2u);
        return;
    }
    // alloc_fs_workspace
    uint32_t result = g.ld32(cinfo + 0x70u) + 2u;
    const uint32_t size = result * 2u;
    uint32_t slot = g.ld32(cinfo + 0x1CCu) + 0x44u;
    for (int32_t i = 0; i < static_cast<int32_t>(g.ld32(cinfo + 0x78u)); ++i, slot += 4u)
    {
        g.st32(slot, alloc(4u, size)); // alloc_large
        result = 0;
    }
    ret(ctx, result);
}
