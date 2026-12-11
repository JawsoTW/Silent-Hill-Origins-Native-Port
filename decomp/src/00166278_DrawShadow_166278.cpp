// 0x166278 DrawShadow_166278(shadow): when the shadow has a texture (+0x18), draws eight flat grey quads (half size
// +0x50 by +0x4C around the origin, nudged around a circle of radius 0.05 when 0x33869C is set) with grey level
// +0x54 * 0x338698 * 1.4 * 31.875 (capped at 255) as one GS packet of 32 vertices and 48 indices on the stack
// (SendPacketToGs (0x247FA8)(packet, 32, +0x38, 0x19), func_2480A8(3, indices, 48), ClearCurrentRecord48). The render
// states 0x1E, 8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB are saved (RwEngine 0x730FD8 +0x14) and set (+0x10: 0x1E / 8 off, 6 /
// 0x14 / 0xC on, 9 = 2, texture 1 = +0x58) around it, with func_2312A8(2, 0x42 / 0x44). Returns what the last render
// state call leaves, or 0 without a texture.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
#include <cstdlib>

// port 5544: PSP SHADOWS (sho patch 0159) for this hand-written copy (ps2_runtime.cpp)
bool ps2xPspShadowQuad5544(const uint8_t *rdram, uint32_t self, uint32_t *colour);

PS2X_DECOMP(0x166278, DrawShadow_166278, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shadow = arg(ctx, 0);
    const Frame frame(ctx, 0x5F0);
    const uint32_t packet = frame.at(0), indices = frame.at(0x480), saved = frame.at(0x4F0);
    const uint32_t engine = 0x730FD8u;
    const auto getState = [&](uint32_t state, uint32_t to) { call(rdram, ctx, runtime, g.ld32(engine + 0x14), {state, to}); };
    const auto setState = [&](uint32_t state, uint32_t value) { return call(rdram, ctx, runtime, g.ld32(engine + 0x10), {state, value}); };

    if (g.ld32(shadow + 0x18) == 0)
        return ret(ctx, 0);
    static constexpr uint32_t kStates[9] = {0x1E, 8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB};
    for (uint32_t k = 0; k < 9; ++k)
        getState(kStates[k], saved + 4 * k);
    setState(0x1E, 0);
    setState(8, 0);
    setState(6, 1);
    setState(0x14, 1);
    setState(0xC, 1);
    setState(9, 2);
    setState(1, g.ld32(shadow + 0x58));
    call(rdram, ctx, runtime, 0x2312A8u, {2, 0x42});

    // PS2RECOMP-QUIRK: mul.s / add.s / neg.s / cvt.w.s go through the recompiler's FPU helpers.
    const float one = fbits(0x3F800000u);
    const float level = mul_s(mul_s(mul_s(g.ldf(shadow + 0x54), g.ldf(0x338698u)), fbits(0x3FB33333u)), fbits(0x41FF0000u));
    int32_t grey = cvtws(level);
    if (!(grey < 0x100))
        grey = 0xFF;
    float wobble = g.ld32(0x33869Cu) != 0 ? fbits(0x3D4CCCCDu) : 0.0f; // 0.05
    // port 5544: PSP SHADOWS: one quad in the middle (no 5 cm nudge) of colour 64 x fade x strength, as 0159 makes the
    // recompiled code do by changing s1 / f25 at the first sinf call (here they are this function's own variables).
    // The 48 indices become 6 at the draw call (0159, unchanged). PS2X_5544_OFF=1: as before.
    static const bool s_off5544 = [] { const char *e = std::getenv("PS2X_5544_OFF"); return e && e[0] == '1'; }();
    if (uint32_t psp = 0; !s_off5544 && ps2xPspShadowQuad5544(rdram, shadow, &psp))
    {
        grey = static_cast<int32_t>(psp);
        wobble = 0.0f;
    }
    const float halfX = g.ldf(shadow + 0x50), halfZ = g.ldf(shadow + 0x4C);
    float angle = fbits(0x3E0C49BAu);
    for (uint32_t q = 0; q < 8; ++q)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u, {}); // Sinf26C590
        const float dx = mul_s(mul_s(ctx->f[0], wobble), halfX);
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u, {}); // Cosf26C3A0
        const float dz = mul_s(mul_s(ctx->f[0], wobble), halfZ);
        const float x0 = add_s(neg_s(halfX), dx), z0 = add_s(neg_s(halfZ), dz);
        const float x1 = add_s(halfX, dx), z1 = add_s(halfZ, dz);
        const uint32_t v = packet + 0x90 * q;
        const float corners[4][2] = {{x0, z0}, {x1, z0}, {x1, z1}, {x0, z1}};
        for (uint32_t c = 0; c < 4; ++c)
        {
            g.stf(v + 0x24 * c, corners[c][0]);
            g.st32(v + 0x24 * c + 4, 0);
            g.stf(v + 0x24 * c + 8, corners[c][1]);
        }
        g.stf(v + 0x1C, one);
        g.stf(v + 0x20, one);
        g.st32(v + 0x40, 0);
        g.stf(v + 0x44, one);
        g.st32(v + 0x64, 0);
        g.st32(v + 0x68, 0);
        g.stf(v + 0x88, one);
        g.st32(v + 0x8C, 0);
        for (uint32_t c = 0; c < 4; ++c)
        {
            const uint32_t colour = v + 0x24 * c + 0xC;
            g.st8(colour, uint8_t(grey));
            g.st8(colour + 1, uint8_t(grey));
            g.st8(colour + 2, uint8_t(grey));
            g.st8(colour + 3, 0xFF);
        }
        const uint32_t first = 4 * q, at = indices + 0xC * q;
        const uint16_t order[6] = {0, 1, 2, 0, 2, 3};
        for (uint32_t i = 0; i < 6; ++i)
            g.st16(at + 2 * i, uint16_t(first + order[i]));
        ctx->f[0] = fbits(0x3F490F87u);
        angle = add_s(angle, ctx->f[0]); // 45 degrees
    }

    if (call(rdram, ctx, runtime, 0x247FA8u, {packet, 0x20, g.ld32(shadow + 0x38), 0x19}) != 0) // SendPacketToGs
    {
        call(rdram, ctx, runtime, 0x2480A8u, {3, indices, 0x30});
        call(rdram, ctx, runtime, 0x248058u, {}); // ClearCurrentRecord48
    }
    for (uint32_t k = 1; k < 9; ++k)
        setState(kStates[k], g.ld32(saved + 4 * k));
    call(rdram, ctx, runtime, 0x2312A8u, {2, 0x44});
    ret(ctx, setState(0x1E, g.ld32(saved)));
}
