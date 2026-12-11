// 0x142E80 RenderShadowMap_142E80(obj, cam): renders the shadow / spot-light camera's view when it is on (+0x1B8; 0
// is
// returned when off). The camera +0x11C is cleared to black (RwCameraClear_225070 (0x225070)) and started
// (RwCameraBeginUpdate_224E88 (0x224E88), ResetPad_1D8340 (0x1D8340)); the ambient light +0x118 is on unless
// 0x3384B0.
// The light's projection is built from the spot frame +0x12C (CopyMatrixFast_24B9F0 (0x24B9F0), the cone's tan,
// TanF_26C680 (0x26C680), _2977F0 (0x2977F0)) and set (SetGlobals33E974_1F3028 (0x1F3028)), the world +0xF0 measured
// (MeasureObject252B00_252B00 (0x252B00)) and drawn (SetGlobal33E970_1F3018 (0x1F3018), WorldForAllWithStats25EA78
// (0x25EA78) with 0x32B or 0x28; ForEachInClassMask25ECA0 (0x25ECA0) of class 0x18 with mask 7, or 6 with bit 0x80 of
// 0x6B3510 set around it). Without 0x3384B0 a white 256 x 256 quad at cam's near plane (+0xC's +0x80) is drawn with
// the
// render states the engine table at 0x730FD8 sets (+0x10) and its 2D draw (+0x20), the texture being 0x338488 or
// +0x1B8.
// Then PacketClearStrips247AA8 (0x247AA8), RwCameraEndUpdate_224E68 (0x224E68) and +0x1A0 = 1.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x142E80, RenderShadowMap_142E80, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), cam = arg(ctx, 1);
    if (g.ld32(obj + 0x1B8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const Frame frame(ctx, 0x240);
    const uint32_t black = frame.at(0), proj = frame.at(0x10), spot = frame.at(0x50), shape = frame.at(0x90);
    const uint32_t quad = frame.at(0xD0);
    for (uint32_t c = 0; c < 4; ++c)
        g.st8(black + c, 0);
    call(rdram, ctx, runtime, 0x225070u, {g.ld32(obj + 0x11C), black, 7});
    call(rdram, ctx, runtime, 0x224E88u, {g.ld32(obj + 0x11C)});
    call(rdram, ctx, runtime, 0x1D8340u);
    g.st8(g.ld32(obj + 0x118) + 2, g.ld32(0x3384B0u) != 0 ? 0 : 1);
    const float zero = 0.0f, one = 1.0f;
    call(rdram, ctx, runtime, 0x24B9F0u, {spot, g.ld32(obj + 0x12C)});
    ctx->f[12] = g.ldf(obj + 0x174);
    for (uint32_t o : {0x2Cu, 0x1Cu, 0xCu})
        g.stf(spot + o, zero);
    g.stf(spot + 0x3C, one);
    call(rdram, ctx, runtime, 0x26C680u);
    // the ones and zeros of the 4x4 at +0x90
    static const uint8_t kShape[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0};
    for (uint32_t i = 0; i < 16; ++i)
        g.stf(shape + 4 * i, kShape[i] ? one : zero);
    call(rdram, ctx, runtime, 0x2977F0u, {proj, shape, spot});
    call(rdram, ctx, runtime, 0x1F3028u, {proj, 0});
    const uint32_t camera = g.ld32(obj + 0x11C);
    call(rdram, ctx, runtime, 0x252B00u, {g.ld32(obj + 0xF0), g.ld32(camera + 4) + 0x40});
    const bool noQuad = g.ld32(0x3384B0u) != 0;
    call(rdram, ctx, runtime, 0x1F3018u, {noQuad ? 0u : 1u});
    call(rdram, ctx, runtime, 0x25EA78u, {g.ld32(obj + 0xF0), noQuad ? 0x32Bu : 0x28u, 0});
    if (g.ld32(0x3384B0u) != 0)
    {
        call(rdram, ctx, runtime, 0x25ECA0u, {0x18, 7, 0});
    }
    else
    {
        g.st64(0x6B3510u, g.ld64(0x6B3510u) | 0x80);
        call(rdram, ctx, runtime, 0x25ECA0u, {0x18, 6, 0});
        g.st64(0x6B3510u, g.ld64(0x6B3510u) & ~0x80ull);
    }
    call(rdram, ctx, runtime, 0x1F3028u, {0, 0});
    if (g.ld32(0x3384B0u) == 0)
    {
        const float depth = g.ldf(g.ld32(cam + 0xC) + 0x80);
        if (depth == 0.0f)
            ctx->fcr31 |= 0x100000u; // the DZ flag, as PS2Recomp's div.s sets it
        const float rhw = FPU_DIV_S(one, depth);
        const uint32_t texture = g.ld32(0x338488u) != 0 ? g.ld32(0x338488u) : g.ld32(obj + 0x1B8);
        const float white = 255.0f, size = 256.0f;
        // the four corners (x, y, u, v): a white quad over the whole 256 x 256 view
        static const uint8_t kCorner[4][4] = {{0, 0, 0, 0}, {1, 0, 1, 0}, {1, 1, 1, 1}, {0, 1, 0, 1}};
        for (uint32_t i = 0; i < 4; ++i)
        {
            const uint32_t v = quad + 0x40 * i;
            g.stf(v + 0, kCorner[i][0] ? size : zero);
            g.stf(v + 4, kCorner[i][1] ? size : zero);
            g.stf(v + 8, depth);
            g.stf(v + 0x18, rhw);
            g.stf(v + 0x10, kCorner[i][2] ? one : zero);
            g.stf(v + 0x14, kCorner[i][3] ? one : zero);
            for (uint32_t c = 0x20; c < 0x30; c += 4)
                g.stf(v + c, white);
        }
        const uint32_t engine = 0x730FD8u;
        auto state = [&](uint32_t which, uint32_t value) {
            const uint32_t set = g.ld32(engine + 0x10);
            setReg(ctx, 2, set);
            call(rdram, ctx, runtime, set, {which, value});
        };
        setReg(ctx, 6, quad + 0xC0);
        state(6, 0);
        state(8, 0);
        state(7, 2);
        state(9, 2);
        state(0xC, 1);
        state(0x14, 1);
        state(1, texture);
        call(rdram, ctx, runtime, 0x2312A8u, {2, 0x84});
        const uint32_t draw = g.ld32(engine + 0x20);
        setReg(ctx, 2, draw);
        call(rdram, ctx, runtime, draw, {5, quad, 4});
        state(6, 1);
        state(8, 1);
        state(0xA, 5);
        state(0xB, 6);
    }
    call(rdram, ctx, runtime, 0x247AA8u, {0});
    call(rdram, ctx, runtime, 0x224E68u, {g.ld32(obj + 0x11C)});
    g.st32(obj + 0x1A0, 1);
    retVoid(ctx);
}
