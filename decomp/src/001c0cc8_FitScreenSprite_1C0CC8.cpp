// 0x1C0CC8 FitScreenSprite_1C0CC8(view): resets the sprite *(view+0x454)'s shape +0x4C to 0, refreshes the screen
// *0x338ACC when it is dirty (+0x90, 0x18ADB0), takes its width / height (+0x94 / +0x98, unsigned) as the sprite's
// centre +0x40 / +0x44 (also +0x458 / +0x45C) and depth +0x9C as +0x48, and places the 8 corner points (16 floats
// from +0) around the centre with the half size of shape 0 in the table 0x3396B8. Unless +0x2C8 is set it then
// scales by 512 / the width of mode *(view+0x260) (table 0x3394D8, 0x1C bytes each, +4) through 0x1C0EB8.
// PS2RECOMP-QUIRK: float results round to nearest and compares follow IEEE rules, as PS2Recomp's FPU macros do; the
// PS2's FPU flushes denormals, clamps overflow to +-max and has no NaN or infinity.
// an unsigned word to float, as the game converts it (halved and doubled when the top bit is set)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1C0CC8, FitScreenSprite_1C0CC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t view = arg(ctx, 0);
    const uint32_t shapes = 0x3396B8u;
    g.st32(g.ld32(view + 0x454u) + 0x4Cu, 0);
    const uint32_t screen = g.ld32(0x338ACCu);
    if (g.ld32(screen + 0x90u) != 0)
        call(rdram, ctx, runtime, 0x18ADB0u, {screen});
    auto toFloat = [](uint32_t w)
    {
        if (static_cast<int32_t>(w) >= 0)
            return static_cast<float>(static_cast<int32_t>(w));
        const float half = static_cast<float>(static_cast<int32_t>((w >> 1) | (w & 1u)));
        return FPU_ADD_S(half, half);
    };
    const float depth = g.ldf(screen + 0x9Cu);
    const uint32_t height = g.ld32(screen + 0x98u);
    const float cx = toFloat(g.ld32(screen + 0x94u));
    g.stf(g.ld32(view + 0x454u) + 0x40u, cx);
    g.stf(view + 0x458u, cx);
    const float cy = toFloat(height);
    g.stf(g.ld32(view + 0x454u) + 0x44u, cy);
    g.stf(view + 0x45Cu, cy);
    g.stf(g.ld32(view + 0x454u) + 0x48u, depth);
    const uint32_t sprite = g.ld32(view + 0x454u);
    const uint32_t shape = g.ld32(sprite + 0x4Cu);
    const uint32_t sizeAt = shapes + shape * 8u;
    const float x = g.ldf(sprite + 0x40u), y = g.ldf(sprite + 0x44u);
    const float left = FPU_SUB_S(x, FPU_MUL_S(g.ldf(sizeAt), 0.5f));
    const float top = FPU_ADD_S(y, FPU_MUL_S(g.ldf(sizeAt + 4u), 0.5f));
    const float bottom = FPU_SUB_S(y, FPU_MUL_S(g.ldf(sizeAt + 4u), 0.5f));
    const float halfW = FPU_MUL_S(g.ldf(sizeAt), 0.5f);
    const float right = FPU_ADD_S(x, halfW);
    const float corners[16] = {left, top, left, top, left, bottom, left, bottom, right, bottom, right, bottom, right, top, right, top};
    for (uint32_t k = 0; k < 16; ++k)
        g.stf(sprite + k * 4u, corners[k]);
    for (uint32_t k = 0; k < 4; ++k) // copies each corner pair over the next, as the game does
    {
        g.st32(sprite + k * 16u + 8u, g.ld32(sprite + k * 16u));
        g.st32(sprite + k * 16u + 12u, g.ld32(sprite + k * 16u + 4u));
    }
    const uint32_t flag = g.ld32(view + 0x2C8u);
    if (flag != 0)
    {
        ctx->f[0] = halfW;
        ctx->f[1] = top;
        ctx->f[2] = bottom;
        ctx->f[3] = right;
        ctx->f[4] = 0.5f;
        setReg(ctx, 4, sizeAt);
        setReg(ctx, 5, shapes + 4u);
        setReg(ctx, 6, 0xFFFFFFFFu);
        ret(ctx, flag);
        return;
    }
    ctx->f[12] = FPU_DIV_S(512.0f, g.ldf(0x3394D8u + g.ld32(view + 0x260u) * 0x1Cu + 4u));
    setReg(ctx, 5, shapes + 4u);
    setReg(ctx, 6, 0xFFFFFFFFu);
    ctx->f[1] = top;
    ctx->f[2] = bottom;
    ctx->f[3] = right;
    ctx->f[4] = 0.5f;
    ctx->f[0] = 512.0f;
    call(rdram, ctx, runtime, 0x1C0EB8u, {view});
    retVoid(ctx);
}
