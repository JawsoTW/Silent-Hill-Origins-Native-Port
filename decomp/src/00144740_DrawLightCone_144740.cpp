// 0x144740 DrawLightCone_144740(cam, light): draws the light's cone as seen by the camera (only with +0x100 set and a
// texture at +0x1BC): a fan of 18 vertices (0x24 apart on the stack: position, colour bytes at +0xC, uv at +0x1C)
// from the
// light's position out 16 steps of pi/8 around, radius = sin(+0x174) * +0x178 at depth cos(+0x174) * +0x178, uv on a
// circle
// of 0.5 around (0.5, 0.5). The fan's grey is 255 * |the camera's "at" . the way to the light| (cvt.w.s), drawn twice
// (SendPacketToGs_247FA8 (0x247FA8), 0x12 vertices, kind 0x19; on failure _248250 (0x248250, 5) and
// ClearCurrentRecord48_248058 (0x248058)): once in the camera's matrix (+0x128) with that grey, once in the light's
// matrix
// moved to the camera's position with 255 minus it. The render states 8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB are saved
// (*(0x730FD8 + 0x14)), set for the draw (*(0x730FD8 + 0x10)), with state 1 = the texture, and put
// back.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x144740, DrawLightCone_144740, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), light = arg(ctx, 1);
    const Frame frame(ctx, 0x3E0);
    if (g.ld32(cam + 0x100) == 0 || g.ld32(cam + 0x1BC) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t verts = frame.at(0), dir = frame.at(0x290), grey = frame.at(0x2A0), dark = frame.at(0x2B0);
    const uint32_t tmp = frame.at(0x2C0), matrix = frame.at(0x2D0), saved = frame.at(0x310);
    const uint32_t lightM = g.ld32(light + 4) + 0x10;
    // how straight the camera looks at the light
    {
        const uint32_t view = g.ld32(cam + 0x128);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, FPU_SUB_S(g.ldf(lightM + 0x30 + o), g.ldf(view + 0x30 + o)));
    }
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const uint32_t view = g.ld32(cam + 0x128);
    const float dx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(view + 0x20)), dy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(view + 0x24));
    const float dz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(view + 0x28));
    float facing = FPU_MUL_S(FPU_ADD_S(FPU_ADD_S(dx, dy), dz), 255.0f);
    if (setCC(ctx, FPU_C_LT_S(facing, 0.0f)))
        facing = FPU_NEG_S(facing);
    const int32_t light8 = cvtWS(facing), dark8 = cvtWS(FPU_SUB_S(255.0f, facing));
    for (uint32_t i = 0; i < 4; ++i)
    {
        g.st8(grey + i, static_cast<uint8_t>(light8));
        g.st8(dark + i, static_cast<uint8_t>(dark8));
    }
    // save the render states, then set them for the draw
    const uint32_t states = 0x730FD8u;
    static const uint32_t kStates[8] = {8, 6, 7, 9, 0xC, 0x14, 0xA, 0xB};
    static const uint32_t kValues[8] = {0, 1, 2, 2, 1, 1, 2, 2};
    setReg(ctx, 6, static_cast<uint32_t>(light8)); // a2: left
    for (uint32_t i = 0; i < 8; ++i)
        call(rdram, ctx, runtime, g.ld32(states + 0x14), {kStates[i], saved + 4 * i});
    for (uint32_t i = 0; i < 8; ++i)
        call(rdram, ctx, runtime, g.ld32(states + 0x10), {kStates[i], kValues[i]});
    call(rdram, ctx, runtime, g.ld32(states + 0x10), {1, g.ld32(cam + 0x1BC)});
    // the fan's centre
    g.stf(tmp + 0, 0.0f);
    g.stf(tmp + 4, 0.0f);
    g.stf(tmp + 8, 0.0f);
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(verts + o, g.ld32(tmp + o));
    const float kHalf = 0.5f, kStep = asFloat(0x3EC90FDAu);
    g.stf(verts + 0x1C, kHalf);
    g.stf(verts + 0x20, kHalf);
    for (uint32_t i = 0; i < 4; ++i)
        g.st8(verts + 0xC + i, g.ld8(grey + i));
    const float spread = g.ldf(cam + 0x174);
    ctx->f[12] = spread;
    call(rdram, ctx, runtime, 0x26C590u);
    const float radius = FPU_MUL_S(ctx->f[0], g.ldf(cam + 0x178));
    ctx->f[12] = spread;
    call(rdram, ctx, runtime, 0x26C3A0u);
    const float depth = FPU_MUL_S(ctx->f[0], g.ldf(cam + 0x178));
    float angle = FPU_MUL_S(g.ldf(view + 0x24), 7.5f), uvAngle = 0.0f;
    // the 17 rim vertices
    for (uint32_t k = 0; k < 17; ++k)
    {
        const uint32_t v = verts + 0x24 + 0x24 * k;
        ctx->f[12] = angle;
        uvAngle = FPU_ADD_S(uvAngle, kStep);
        call(rdram, ctx, runtime, 0x26C590u);
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        angle = FPU_ADD_S(angle, kStep);
        call(rdram, ctx, runtime, 0x26C3A0u);
        g.stf(tmp + 0, FPU_MUL_S(s, radius));
        g.stf(tmp + 8, depth);
        g.stf(tmp + 4, FPU_MUL_S(ctx->f[0], radius));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(v + o, g.ld32(tmp + o));
        setReg64(ctx, 6, g.ld64(tmp)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(tmp + 8));
        ctx->f[12] = uvAngle;
        call(rdram, ctx, runtime, 0x26C590u);
        const float us = ctx->f[0];
        ctx->f[12] = uvAngle;
        call(rdram, ctx, runtime, 0x26C3A0u);
        g.stf(v + 0x1C, FPU_ADD_S(FPU_MUL_S(us, kHalf), kHalf));
        g.stf(v + 0x20, FPU_ADD_S(FPU_MUL_S(ctx->f[0], kHalf), kHalf));
        for (uint32_t i = 0; i < 4; ++i)
            g.st8(v + 0xC + i, g.ld8(grey + i));
    }
    // once in the camera's matrix
    if (call(rdram, ctx, runtime, 0x247FA8u, {verts, 0x12, g.ld32(cam + 0x128), 0x19}) != 0)
    {
        call(rdram, ctx, runtime, 0x248250u, {5});
        call(rdram, ctx, runtime, 0x248058u);
    }
    // once in the light's matrix at the camera's position, darker
    {
        const uint32_t eye = g.ld32(cam + 0x128);
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.st64(matrix + o, g.ld64(lightM + o));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(matrix + 0x30 + o, g.ld32(eye + 0x30 + o));
        setReg64(ctx, 8, g.ld64(eye + 0x30)); // t0: left by the copy
        for (uint32_t k = 0; k < 18; ++k)
            for (uint32_t i = 0; i < 4; ++i)
                g.st8(verts + 0xC + 0x24 * k + i, g.ld8(dark + i));
    }
    if (call(rdram, ctx, runtime, 0x247FA8u, {verts, 0x12, matrix, 0x19}) != 0)
    {
        call(rdram, ctx, runtime, 0x248250u, {5});
        call(rdram, ctx, runtime, 0x248058u);
    }
    // put the render states back
    for (uint32_t i = 0; i < 8; ++i)
        call(rdram, ctx, runtime, g.ld32(states + 0x10), {kStates[i], g.ld32(saved + 4 * i)});
    retVoid(ctx);
}
