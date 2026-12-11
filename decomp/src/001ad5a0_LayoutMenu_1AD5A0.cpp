// 0x1AD5A0 LayoutMenu_1AD5A0(menu): with a font (+0x30) and the text scale +0x1C times the base sizes at 0x3390D0
// / 0x3390D4, measures the title (+8, 0x2175F8 into the size +0x28 / +0x2C), widens it to every item's text (the
// *(menu + 0xBC) items from +0x4C, 0x1C bytes each, 0x2174A8) and adds one line height (twice the scaled size) per
// item, centres the box on the 512x448 screen (+0x20 / +0x24, copied with the size to +0x3C), places the items one
// line apart below the title (+0x58: x, y, w, h) and finally grows the box by a margin of one line height.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1AD5A0, LayoutMenu_1AD5A0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t menu = arg(ctx, 0);
    const uint32_t font = g.ld32(menu + 0x30u);
    if (font == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    const float scale = g.ldf(menu + 0x1Cu);
    const float size = FPU_MUL_S(g.ldf(0x3390D0u), scale);
    const float line = FPU_ADD_S(size, size);
    ctx->f[12] = size;
    ctx->f[13] = FPU_MUL_S(g.ldf(0x3390D4u), scale);
    call(rdram, ctx, runtime, 0x2175F8u, {g.ld32(menu + 8u), font, menu + 0x28u, menu + 0x2Cu});
    const float titleHeight = g.ldf(menu + 0x2Cu);
    int32_t count = static_cast<int32_t>(g.ld32(menu + 0xBCu));
    if (count != 0)
    {
        g.stf(menu + 0x2Cu, FPU_ADD_S(titleHeight, line));
        for (int32_t i = 0; i < count; i = i + 1, count = static_cast<int32_t>(g.ld32(menu + 0xBCu)))
        {
            ctx->f[12] = size;
            ctx->f[13] = 0.0f;
            call(rdram, ctx, runtime, 0x2174A8u, {g.ld32(menu + 8u), g.ld32(menu + 0x4Cu + static_cast<uint32_t>(i) * 0x1Cu)});
            const float width = ctx->f[0];
            if (FPU_C_OLT_S(g.ldf(menu + 0x28u), width))
                g.stf(menu + 0x28u, width);
            g.stf(menu + 0x2Cu, FPU_ADD_S(g.ldf(menu + 0x2Cu), line));
        }
    }
    g.stf(menu + 0x20u, FPU_MUL_S(FPU_SUB_S(512.0f, g.ldf(menu + 0x28u)), 0.5f));
    g.stf(menu + 0x24u, FPU_MUL_S(FPU_SUB_S(448.0f, g.ldf(menu + 0x2Cu)), 0.5f));
    for (uint32_t k = 0; k < 16; k += 4)
        g.st32(menu + 0x3Cu + k, g.ld32(menu + 0x20u + k));
    count = static_cast<int32_t>(g.ld32(menu + 0xBCu));
    uint32_t v0 = static_cast<uint32_t>(count);
    if (count != 0)
    {
        float y = FPU_ADD_S(titleHeight, line);
        int32_t i = 0;
        for (; i < count; ++i, count = static_cast<int32_t>(g.ld32(menu + 0xBCu)))
        {
            const uint32_t row = menu + 0x58u + static_cast<uint32_t>(i) * 0x1Cu;
            g.st32(row, g.ld32(menu + 0x20u));
            g.stf(row + 4u, FPU_ADD_S(g.ldf(menu + 0x24u), y));
            y = FPU_ADD_S(y, line);
            g.st32(row + 8u, g.ld32(menu + 0x28u));
            g.st32(row + 0xCu, g.ld32(menu + 0x2Cu));
            v0 = 0;
        }
        setReg(ctx, 4, static_cast<uint32_t>(i));
    }
    ctx->f[5] = FPU_ADD_S(line, line);
    ctx->f[1] = FPU_MUL_S(line, 0.5f);
    ctx->f[4] = FPU_SUB_S(g.ldf(menu + 0x20u), line);
    ctx->f[2] = FPU_ADD_S(g.ldf(menu + 0x28u), ctx->f[5]);
    ctx->f[3] = FPU_SUB_S(g.ldf(menu + 0x24u), ctx->f[1]);
    ctx->f[0] = FPU_ADD_S(g.ldf(menu + 0x2Cu), line);
    g.stf(menu + 0x20u, ctx->f[4]);
    g.stf(menu + 0x28u, ctx->f[2]);
    g.stf(menu + 0x24u, ctx->f[3]);
    g.stf(menu + 0x2Cu, ctx->f[0]);
    ret(ctx, v0);
}
