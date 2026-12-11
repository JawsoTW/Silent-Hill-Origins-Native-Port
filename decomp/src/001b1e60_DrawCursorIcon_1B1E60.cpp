// 0x1B1E60 DrawCursorIcon(object, dt f12): draws a cursor's frame and icon. Nothing is drawn for kind +0x23C = -1.
// The colour is grey (0x7F) when +0x238 is set; otherwise the shared angle [0x3391F0] advances by dt * 360 (times 5
// while +0x230 is above 0) and wraps at 360, and the colour pulses with 127 * sin(angle) + 127 (the green and blue
// halved, and the glow at the end drawn, while +0x230 is above 0). Texture 8 is drawn as a 40x40 quad at (220, 358),
// then texture 2 * kind (+1 when +0x230 is 0 or more) as a 32x32 quad at (224, 362) in white, and for the glow
// texture 12 again at (220, 358). Each texture's +0x50 is set to (& 0xFFFF00FF) | 0x3300 and bound through the
// device (state 1); states 9 / 0xA / 0xB are set around the draws and 0xA / 0xB put back.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1B1E60, DrawCursorIcon, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t object = arg(ctx, 0);
    const Frame frame(ctx, 0x1E0);
    const int saves[8][2] = {{19, 0x170}, {16, 0x1A0}, {17, 0x190}, {18, 0x180}, {20, 0x160}, {21, 0x150}, {22, 0x140}, {31, 0x130}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    const uint32_t fsaves[5][2] = {{20, 0x1B0}, {24, 0x1D0}, {23, 0x1C8}, {22, 0x1C0}, {21, 0x1B8}};
    for (const auto &fs : fsaves)
        g.stf(frame.at(fs[1]), ctx->f[fs[0]]);
    const auto finish = [&]() {
        for (const auto &sv : saves)
            std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
        for (const auto &fs : fsaves)
            ctx->f[fs[0]] = g.ldf(frame.at(fs[1]));
        retVoid(ctx); // v0 is whatever was left in it
    };
    const auto callAt = [&](uint32_t fn) { call(rdram, ctx, runtime, fn, {}); return static_cast<uint32_t>(reg64(ctx, 2)); };
    // device calls: +0x10 sets a state, +0x14 reads one
    const auto device = [&](uint32_t slot, uint32_t a0, uint32_t a1) {
        setReg(ctx, 2, g.ld32(0x730FD8u + slot));
        setReg(ctx, 4, a0);
        setReg(ctx, 5, a1);
        callAt(g.ld32(0x730FD8u + slot));
    };
    const uint32_t colour = frame.at(0x110u), quad = frame.at(0x10u);
    const auto setRgb = [&](uint32_t r, uint32_t gb) {
        g.st8(colour, static_cast<uint8_t>(r));
        g.st8(colour + 1u, static_cast<uint8_t>(gb));
        g.st8(colour + 2u, static_cast<uint8_t>(gb));
    };
    // binds texture kind: +0x50 = (& 0xFFFF00FF) | 0x3300, then device state 1 = its raster
    const auto bind = [&](uint32_t kind, bool first) {
        setReg(ctx, 4, kind);
        const uint32_t texture = callAt(0x1B33F8u); // GetByKind_1B33F8
        setReg(ctx, 6, texture);
        const uint32_t word = (g.ld32(texture + 0x50u) & 0xFFFF00FFu) | 0x3300u;
        g.st32(texture + 0x50u, word);
        return std::pair<uint32_t, bool>(g.ld32(texture), first);
    };
    const auto drawQuad = [&](float x, float y, float size) {
        ctx->f[16] = g.ldf(0x730FE0u);
        g.stf(frame.at(0u), 1.0f);
        g.stf(frame.at(8u), 1.0f);
        ctx->f[12] = x;
        ctx->f[13] = y;
        ctx->f[14] = size;
        ctx->f[15] = size;
        ctx->f[17] = 1.0f;
        ctx->f[18] = 0.0f;
        ctx->f[19] = 0.0f;
        setReg(ctx, 4, quad);
        setReg(ctx, 5, colour);
        setReg(ctx, 6, 0u);
        callAt(0x1B38A8u); // SetSpriteQuad_1B38A8
        setReg(ctx, 4, quad);
        setReg(ctx, 5, 4u);
        callAt(0x1B3FE0u); // CallHook730FF8_4
    };
    setReg(ctx, 19, object);
    ctx->f[20] = ctx->f[12];

    setReg(ctx, 2, 0xFFFFFFFFu);
    if (g.ld32(object + 0x23Cu) == 0xFFFFFFFFu)
        return finish();
    for (uint32_t k = 0; k < 4u; ++k)
        g.st8(colour + k, 0xFFu);
    setReg(ctx, 22, 0u);
    bool glow = false;
    if (g.ld32(object + 0x238u) != 0)
        setRgb(0x7Fu, 0x7Fu);
    else
    {
        setReg(ctx, 16, 0x340000u);
        constexpr uint32_t kAngle = 0x3391F0u;
        const bool fast = lt_s(0.0f, g.ldf(object + 0x230u));
        float pi;
        const uint32_t piBits = 0x40490FD8u;
        std::memcpy(&pi, &piBits, 4);
        ctx->f[1] = pi;
        ctx->f[0] = 180.0f;
        ctx->f[12] = div_s(mul_s(g.ldf(kAngle), pi), 180.0f);
        callAt(0x26C590u); // Sinf26C590
        ctx->f[12] = 360.0f;
        ctx->f[2] = 127.0f;
        float angle;
        if (fast)
        {
            ctx->f[4] = 5.0f;
            ctx->f[1] = mul_s(mul_s(ctx->f[20], 360.0f), 5.0f);
            ctx->f[0] = mul_s(ctx->f[0], 127.0f);
            ctx->f[3] = g.ldf(kAngle);
            angle = add_s(ctx->f[3], ctx->f[1]);
        }
        else
        {
            ctx->f[3] = mul_s(ctx->f[20], 360.0f);
            ctx->f[1] = g.ldf(kAngle);
            ctx->f[0] = mul_s(ctx->f[0], 127.0f);
            angle = add_s(ctx->f[1], ctx->f[3]);
        }
        const int32_t wave = cvtws(ctx->f[0]);
        std::memcpy(&ctx->f[2], &wave, 4);
        const uint32_t level = static_cast<uint32_t>(wave) + 0x7Fu;
        g.stf(kAngle, angle);
        if (fast)
            ctx->f[0] = angle;
        else
            ctx->f[1] = angle;
        if (lt_s(360.0f, angle))
        {
            ctx->f[0] = sub_s(angle, 360.0f);
            g.stf(kAngle, ctx->f[0]);
        }
        if (fast)
        {
            setReg(ctx, 3, level);
            const uint32_t half = static_cast<uint32_t>(static_cast<int32_t>(level + (level >> 31)) >> 1);
            setReg(ctx, 2, half);
            glow = true;
            setReg(ctx, 22, 1u);
            setRgb(level, half);
        }
        else
        {
            setReg(ctx, 2, level);
            setRgb(level, level);
        }
    }

    // the frame: texture 8, 40x40 at (220, 358)
    setReg(ctx, 18, 0xFFFF0000u);
    setReg(ctx, 4, 8u);
    const uint32_t frameTexture = callAt(0x1B33F8u); // GetByKind_1B33F8
    setReg(ctx, 18, 0xFFFF00FFu);
    setReg(ctx, 6, frameTexture);
    setReg(ctx, 3, 0x730000u);
    setReg(ctx, 17, 0x730FD8u);
    const uint32_t frameRaster = g.ld32(frameTexture);
    setReg(ctx, 16, frameRaster);
    g.st32(frameTexture + 0x50u, (g.ld32(frameTexture + 0x50u) & 0xFFFF00FFu) | 0x3300u);
    ctx->f[21] = 0.0f;
    setReg(ctx, 21, 0x730FC8u);
    ctx->f[20] = 1.0f;
    ctx->f[22] = 40.0f;
    setReg(ctx, 20, 0xFFu);
    device(0x10u, 9u, 1u);
    ctx->f[23] = 220.0f;
    ctx->f[24] = 358.0f;
    device(0x10u, 1u, frameRaster);
    device(0x14u, 0xAu, frame.at(0x120u));
    device(0x14u, 0xBu, frame.at(0x124u));
    device(0x10u, 0xAu, 5u);
    device(0x10u, 0xBu, 2u);
    setReg(ctx, 16, colour);
    drawQuad(220.0f, 358.0f, 40.0f);
    device(0x10u, 0xAu, g.ld32(frame.at(0x120u)));
    device(0x10u, 0xBu, g.ld32(frame.at(0x124u)));

    // the icon: texture 2 * kind (+1 when +0x230 >= 0), 32x32 at (224, 362), white
    ctx->f[0] = g.ldf(object + 0x230u);
    const uint32_t kind = g.ld32(object + 0x23Cu);
    setReg(ctx, 2, kind);
    setRgb(0xFFu, 0xFFu);
    const auto icon = bind((kind << 1) + (le_s(0.0f, ctx->f[0]) ? 1u : 0u), false);
    device(0x10u, 1u, icon.first);
    drawQuad(224.0f, 362.0f, 32.0f);
    if (glow)
    {
        device(0x14u, 0xAu, frame.at(0x128u));
        device(0x14u, 0xBu, frame.at(0x12Cu));
        device(0x10u, 0xAu, 5u);
        device(0x10u, 0xBu, 6u);
        setReg(ctx, 4, 0xCu);
        const uint32_t glowTexture = callAt(0x1B33F8u); // GetByKind_1B33F8 (no +0x50 change)
        device(0x10u, 1u, g.ld32(glowTexture));
        setRgb(0xFFu, 0xFFu);
        drawQuad(220.0f, 358.0f, 40.0f);
        device(0x10u, 0xAu, g.ld32(frame.at(0x128u)));
        device(0x10u, 0xBu, g.ld32(frame.at(0x12Cu)));
    }
    finish();
}
