// 0x1C03E8 ZoomRect_1C03E8(rect, scaleParts, size f12): zooms the {x, y, w, h} rectangle about the screen centre
// (256, 224) by trunc(size) / w when that is above 0 and fits it on screen (0x1C0598). With scaleParts set it
// then hands the scale w / 1920 to 0x1C18E8 and 0x1C0EB8 and scales two float pairs by it: the one at
// *(rect + 0x454) + 0x40 into rect + 0x458 and the one at rect + 0x2EC into rect + 0x2E4. When rect + 0x2C8 is
// set the rectangle is moved to (256, 224) minus the pair at 0x2E4 (or at 0x2EC when rect + 0x2CC is 0) and fitted
// again.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C03E8, ZoomRect_1C03E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t rect = arg(ctx, 0), scaleParts = arg(ctx, 1);
    const float size = static_cast<float>(cvtWS(ctx->f[12]));
    const float width = g.ldf(rect + 8u);
    const float ratio = FPU_DIV_S(size, width);
    ctx->f[1] = 0.0f;
    ctx->f[4] = width;
    ctx->f[6] = ratio;
    if (FPU_C_OLT_S(0.0f, ratio))
    {
        const float x = g.ldf(rect), y = g.ldf(rect + 4u), h = g.ldf(rect + 0xCu);
        const float left = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(x, 256.0f), ratio), 256.0f);
        const float top = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(y, 224.0f), ratio), 224.0f);
        const float right = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(FPU_ADD_S(x, width), 256.0f), ratio), 256.0f);
        const float bottom = FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(FPU_ADD_S(y, h), 224.0f), ratio), 224.0f);
        g.stf(rect, left);
        g.stf(rect + 4u, top);
        g.stf(rect + 8u, FPU_SUB_S(right, left));
        g.stf(rect + 0xCu, FPU_SUB_S(bottom, top));
        call(rdram, ctx, runtime, 0x1C0598u, {rect});
    }
    ctx->f[1] = g.ldf(rect + 8u);
    ctx->f[0] = 1920.0f;
    const float scale = FPU_DIV_S(ctx->f[1], 1920.0f);
    if (scaleParts != 0)
    {
        auto scalePair = [&](uint32_t to, uint32_t from)
        {
            g.st32(to, g.ld32(from)); // an unaligned 8-byte copy in the game (ldl/ldr, sdl/sdr)
            g.st32(to + 4u, g.ld32(from + 4u));
            ctx->f[0] = FPU_MUL_S(g.ldf(to), scale);
            ctx->f[1] = FPU_MUL_S(g.ldf(to + 4u), scale);
            g.stf(to, ctx->f[0]);
            g.stf(to + 4u, ctx->f[1]);
        };
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x1C18E8u, {rect});
        ctx->f[12] = scale;
        call(rdram, ctx, runtime, 0x1C0EB8u, {rect});
        scalePair(rect + 0x458u, g.ld32(rect + 0x454u) + 0x40u);
        scalePair(rect + 0x2E4u, rect + 0x2ECu);
    }
    setReg(ctx, 4, rect);
    if (g.ld32(rect + 0x2C8u) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const bool own = g.ld32(rect + 0x2CCu) != 0;
    const uint32_t offset = own ? rect + 0x2E4u : rect + 0x2ECu;
    ctx->f[3] = g.ldf(offset);
    ctx->f[2] = g.ldf(offset + 4u);
    ctx->f[1] = FPU_SUB_S(256.0f, ctx->f[3]);
    ctx->f[0] = FPU_SUB_S(224.0f, ctx->f[2]);
    g.stf(rect, ctx->f[1]);
    g.stf(rect + 4u, ctx->f[0]);
    (static_cast<void>(call(rdram, ctx, runtime, 0x1C0598u, {rect})), retVoid(ctx));
}
