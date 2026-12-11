// 0x145418 DrawSunGlare_145418(cam): the sun's glare (only with +0x100 and +0x1C0 set). +0x18C (how straight the
// camera
// looks at the sun) starts at 0. The sun is the view's (0x730FC8) object +4; when the camera's "at" (+0x128 +0x20)
// points at
// it by more than 0.001, the camera position goes through the camera matrix and the view's (+0x20) to the screen
// (ModuleHook8_24EBA8 (0x24EBA8)): +0x194 / +0x198 = x * 512 / depth, y * 448 / depth. On screen (0..512, 0..448,
// depth at
// least 0.01) +0x18C keeps the dot, and with render states set (*(0x730FD8 + 0x10): 8 = 0, 7 = 2, 9 = 2, 0xC = 1,
// 0x14 = 1,
// 0xA = 2, 0xB = 2, 1 = 0, 6 = 0) a quad round the sun (its right and up times depth * 0.03, from the camera
// position) is
// drawn twice (SendPacketToGs_247FA8 (0x247FA8), 4 vertices, kind 0x18; on failure _248250 (0x248250, 5) and
// ClearCurrentRecord48_248058 (0x248058)): black and clear, then with state 6 = 1 black and solid. Then the glare
// itself
// (DrawFullScreen_1E7AA8_1E7AA8 (0x1E7AA8) with 0x33E780 and +0x10C at that screen point) and the states put back
// (8 = 1, 6 = 1, 7 = 2, 9 = 2, 0xA = 5, 0xB = 6).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's
// c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x145418, DrawSunGlare_145418, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0x190);
    g.st32(cam + 0x18C, 0);
    if (g.ld32(cam + 0x100) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(cam + 0x1C0) == 0)
    {
        ret(ctx, 0x730000u); // v0: left from a lui
        return;
    }
    const uint32_t view = g.ld32(0x730FC8u), sun = g.ld32(view + 4), sunM = sun + 0x10;
    const uint32_t dir = frame.at(0), origin = frame.at(0x10), world = frame.at(0x20), screen = frame.at(0x30);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(dir + o, FPU_SUB_S(g.ldf(sunM + 0x30 + o), g.ldf(g.ld32(cam + 0x128) + 0x30 + o)));
    call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
    const uint32_t camM = g.ld32(cam + 0x128);
    const float dx = FPU_MUL_S(g.ldf(dir + 0), g.ldf(camM + 0x20)), dy = FPU_MUL_S(g.ldf(dir + 4), g.ldf(camM + 0x24));
    const float dz = FPU_MUL_S(g.ldf(dir + 8), g.ldf(camM + 0x28));
    const float facing = FPU_ADD_S(FPU_ADD_S(dx, dy), dz);
    ctx->f[0] = dz; // f0: left
    if (setCC(ctx, FPU_C_LE_S(facing, asFloat(0x3A83126Fu))))
    {
        retVoid(ctx);
        return;
    }
    // to the screen
    g.stf(origin + 8, 0.0f);
    g.stf(origin + 4, 0.0f);
    g.stf(origin + 0, 0.0f);
    call(rdram, ctx, runtime, 0x24EBA8u, {world, origin, camM});
    call(rdram, ctx, runtime, 0x24EBA8u, {screen, world, view + 0x20});
    const float depth = g.ldf(screen + 8);
    ctx->f[0] = asFloat(0x3C23D70Au); // f0: left
    if (setCC(ctx, FPU_C_LT_S(depth, ctx->f[0])))
    {
        g.stf(cam + 0x18C, 0.0f);
        retVoid(ctx);
        return;
    }
    const float inv = FPU_DIV_S(1.0f, depth);
    float sx = FPU_MUL_S(FPU_MUL_S(g.ldf(screen + 0), inv), 256.0f);
    float sy = FPU_MUL_S(FPU_MUL_S(g.ldf(screen + 4), inv), 224.0f);
    sx = FPU_ADD_S(sx, sx);
    sy = FPU_ADD_S(sy, sy);
    ctx->f[0] = 224.0f; // f0: left
    g.stf(cam + 0x194, sx);
    g.stf(cam + 0x198, sy);
    if (setCC(ctx, FPU_C_LT_S(sx, 0.0f)) || setCC(ctx, FPU_C_LT_S(sy, 0.0f)))
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 512.0f;
    if (setCC(ctx, FPU_C_LE_S(512.0f, sx)))
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 448.0f;
    if (setCC(ctx, FPU_C_LE_S(448.0f, sy)))
    {
        retVoid(ctx);
        return;
    }
    g.stf(cam + 0x18C, facing);
    const uint32_t states = 0x730FD8u;
    auto state = [&](uint32_t which, uint32_t value) {
        call(rdram, ctx, runtime, g.ld32(states + 0x10), {which, value});
    };
    state(8, 0);
    state(7, 2);
    state(9, 2);
    state(0xC, 1);
    state(0x14, 1);
    state(0xA, 2);
    state(0xB, 2);
    state(1, 0);
    state(6, 0);
    // a quad round the sun: up, right, down, left of the camera position
    const float size = FPU_MUL_S(g.ldf(screen + 8), asFloat(0x3CF5C28Fu));
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(origin + o, g.ld32(g.ld32(cam + 0x128) + 0x30 + o));
    const uint32_t right = frame.at(0xD0), up = frame.at(0xE0), tmp = frame.at(0xF0), quad = frame.at(0x40);
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(right + o, FPU_MUL_S(g.ldf(sunM + o), size));
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(up + o, FPU_MUL_S(g.ldf(sunM + 0x10 + o), size));
    auto corner = [&](uint32_t k, uint32_t by, bool add) {
        for (uint32_t o = 0; o < 12; o += 4)
        {
            const float a = g.ldf(origin + o), b = g.ldf(by + o);
            g.stf(tmp + o, add ? FPU_ADD_S(a, b) : FPU_SUB_S(a, b));
        }
        const uint32_t v = quad + 0x24 * k;
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(v + o, g.ld32(tmp + o));
        for (uint32_t i = 0; i < 4; ++i)
            g.st8(v + 0xC + i, 0);
    };
    corner(0, up, true);
    corner(1, right, true);
    corner(2, up, false);
    corner(3, right, false);
    auto draw = [&]() {
        if (call(rdram, ctx, runtime, 0x247FA8u, {quad, 4, 0, 0x18}) != 0)
        {
            call(rdram, ctx, runtime, 0x248250u, {5});
            call(rdram, ctx, runtime, 0x248058u);
        }
    };
    draw();
    for (uint32_t k = 0; k < 4; ++k)
    {
        const uint32_t c = quad + 0x24 * k + 0xC;
        g.st8(c + 0, 0);
        g.st8(c + 1, 0);
        g.st8(c + 2, 0);
        g.st8(c + 3, 0xFF);
    }
    state(6, 1);
    draw();
    ctx->f[13] = g.ldf(cam + 0x198);
    ctx->f[12] = g.ldf(cam + 0x194);
    call(rdram, ctx, runtime, 0x1E7AA8u, {g.ld32(0x33E780u), g.ld32(cam + 0x10C)});
    state(8, 1);
    state(6, 1);
    state(7, 2);
    state(9, 2);
    state(0xA, 5);
    state(0xB, 6);
    retVoid(ctx);
}
