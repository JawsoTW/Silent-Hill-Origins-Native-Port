// 0x212048 SelectColors(cinfo): libjpeg's jquant2 select_colors (quantizer +0x1CC: {+0x10 colormap, +0x14 colours
// wanted, +0x1C needs zeroing}). The colormap goes in +0x88; a box list of one 0x28-byte box per colour wanted is
// allocated (memory manager +4's first callback(cinfo, 1, n * 0x28)); the first box covers the whole histogram
// (0..0x1F, 0..0x3F, 0..0x1F) and is shrunk (0x210678, update_box), the boxes split (0x210B88, median_cut(cinfo,
// boxes, 1, n)) and each one's colour computed (0x210DB0, compute_color(cinfo, box, i)). The count goes in +0x84
// and is traced (code 0x60, level 1); the histogram is marked for zeroing. Returns what the trace call answers.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x212048, SelectColors, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cinfo = arg(ctx, 0);
    const Frame frame(ctx, 0x70);

    const uint32_t quant = g.ld32(cinfo + 0x1CCu);
    const uint32_t mem = g.ld32(cinfo + 4u);
    g.st32(cinfo + 0x88u, g.ld32(quant + 0x10u));
    const uint32_t wanted = g.ld32(quant + 0x14u);
    const int64_t product = static_cast<int64_t>(static_cast<int32_t>(wanted)) * 0x28;
    ctx->lo = sext(static_cast<uint32_t>(product));
    ctx->hi = sext(static_cast<uint32_t>(static_cast<uint64_t>(product) >> 32));
    const uint32_t fn = g.ld32(mem);
    setReg(ctx, 2, fn);
    setReg(ctx, 3, mem);
    const uint32_t boxes = call(rdram, ctx, runtime, fn, {cinfo, 1u, static_cast<uint32_t>(product)});
    g.st32(boxes + 0x0u, 0);
    g.st32(boxes + 0x8u, 0);
    g.st32(boxes + 0x10u, 0);
    g.st32(boxes + 0xCu, 0x3F);
    g.st32(boxes + 0x14u, 0x1F);
    g.st32(boxes + 0x4u, 0x1F);
    call(rdram, ctx, runtime, 0x210678u, {cinfo, boxes}); // update_box
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x210B88u, {cinfo, boxes, 1u, wanted}));
    for (int32_t i = 0; i < count; ++i) // PS2Recomp's blez looks at the low 32 bits (the same here: a 32-bit count)
        call(rdram, ctx, runtime, 0x210DB0u, {cinfo, boxes + static_cast<uint32_t>(i) * 0x28u, static_cast<uint32_t>(i)}); // compute_color
    g.st32(cinfo + 0x84u, static_cast<uint32_t>(count));
    g.st32(g.ld32(cinfo) + 0x14u, 0x60u);
    g.st32(g.ld32(cinfo) + 0x18u, static_cast<uint32_t>(count));
    const uint32_t emit = g.ld32(g.ld32(cinfo) + 4u);
    setReg(ctx, 3, g.ld32(cinfo));
    const uint32_t result = call(rdram, ctx, runtime, emit, {cinfo, 1u});
    g.st32(quant + 0x1Cu, 1);
    ret(ctx, result);
}
