// 0x143430 DrawShadowPass_143430(obj): with a target to draw (+0x1B8) renders it into the light's view: +0x110
// is 1 for the object at 0x338480, else func_1451B0 (0x1451B0)'s answer. The raster is +0x1B8, or 0x338488 when set,
// or
// 0x33848C when 0x3384B0 is clear (render states through the function at 0x730FE8: 1 = raster, 6 / 8 = 1, 2 = 3, 10 =
// 7, 11 = 2; func_247F70 (0x247F70)(0xFF000000) first). The light's colour is the negated +0x20 / +0x24 / +0x28 of
// the
// camera +0x12C (func_1F3028 (0x1F3028)(+0x130, colours)); the view (+0x130) is built from the camera's matrix, a
// projection with 1 / tan(+0x174) and a fixed offset / half-scale matrix (func_2977F0 (0x2977F0) twice); then the
// world
// +0xF0 and the classes 8 / 7 are drawn (func_25EA78 (0x25EA78), func_25ECA0 (0x25ECA0)) with func_1F3018
// (0x1F3018)(4),
// the colours cleared and render state 2 set back to 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x143430, DrawShadowPass_143430, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x160);
    if (g.ld32(obj + 0x1B8) == 0)
    {
        ret(ctx, 0x340000u); // the lui of the globals' address, left in v0
        return;
    }
    if (g.ld32(0x338480u) == obj)
        g.st32(obj + 0x110, 1);
    else
        g.st32(obj + 0x110, call(rdram, ctx, runtime, 0x1451B0u));
    uint32_t raster = g.ld32(obj + 0x1B8);
    if (g.ld32(0x338488u) != 0)
        raster = g.ld32(0x338488u);
    if (g.ld32(0x3384B0u) == 0)
        raster = g.ld32(0x33848Cu);
    const uint32_t view = obj + 0x130;
    call(rdram, ctx, runtime, 0x247F70u, {0xFF000000u});
    auto renderState = [&](uint32_t state, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(0x730FE8u), {state, value});
    };
    renderState(1, raster);
    renderState(6, 1);
    renderState(8, 1);
    renderState(2, 3);
    renderState(10, 7);
    renderState(11, 2);
    const float zero = 0.0f, one = 1.0f;
    const uint32_t colours = frame.at(0);
    g.stf(colours + 0x30, zero);
    g.stf(colours + 0x34, zero);
    g.stf(colours + 0x38, zero);
    const uint32_t camera = g.ld32(obj + 0x12C);
    for (uint32_t c = 0; c < 3; ++c)
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.stf(colours + 0x10 * c + i, FPU_NEG_S(g.ldf(camera + 0x20 + 4 * c)));
    call(rdram, ctx, runtime, 0x1F3028u, {view, colours});
    const uint32_t matrix = frame.at(0x40), scale = frame.at(0x80), projection = frame.at(0xC0);
    call(rdram, ctx, runtime, 0x24B9F0u, {matrix, g.ld32(obj + 0x12C)});
    const float half = 0.5f, minusHalf = -0.5f;
    ctx->f[12] = g.ldf(obj + 0x174);
    // the matrix's free words, then the offset / half-scale matrix (rows of four)
    g.stf(matrix + 0x2C, zero);
    g.stf(matrix + 0x1C, zero);
    g.stf(matrix + 0xC, zero);
    g.stf(matrix + 0x3C, one);
    const float offsetRows[16] = {minusHalf, 0, 0, 0, 0, minusHalf, 0, 0, 0, 0, 0, one, half, half, one, 0};
    for (uint32_t i = 0; i < 16; ++i)
        g.stf(scale + 4 * i, offsetRows[i]);
    call(rdram, ctx, runtime, 0x26C680u);
    if (ctx->f[0] == 0.0f)
        ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
    ctx->f[0] = FPU_DIV_S(one, ctx->f[0]);
    const float projectionRows[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, one, one, 0, 0, 0, 0};
    for (uint32_t i = 0; i < 16; ++i)
        g.stf(projection + 4 * i, projectionRows[i]);
    g.stf(projection + 0x14, ctx->f[0]);
    g.stf(projection + 0, ctx->f[0]);
    call(rdram, ctx, runtime, 0x2977F0u, {view, projection, matrix});
    call(rdram, ctx, runtime, 0x2977F0u, {view, scale, view});
    call(rdram, ctx, runtime, 0x1F3018u, {4});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(obj + 0xF0), 0xB, 0});
    call(rdram, ctx, runtime, 0x25ECA0u, {8, 7, 0});
    call(rdram, ctx, runtime, 0x1F3028u, {0, 0});
    (static_cast<void>(call(rdram, ctx, runtime, g.ld32(0x730FE8u), {2, 1})), retVoid(ctx));
}
