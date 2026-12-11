// 0x1436F0 DrawLightOnAtomic_1436F0(light, atomic): draws the light's (torch / projector) pool on one atomic as
// a projected-texture polygon. With a texture (+0x1B8, or the override *0x338488): one face of the atomic's
// bounding box (GetPluginCounter_21B3A8 of its geometry +0x18: the corners min, (min x, max y, min z), max,
// (max x, min y, max z)) put in the world by its frame's LTM (RwFrameGetLTM_226528, after UpdateKeyframe
// 254B80 when +0x4C bit 1; ModuleHookC_24EBE8 = transform points) is clipped (ClipPolygonToPlane_203488) to the
// plane in front of the light (+0x12C's at through +0x128's position), the camera frustum *0x730FC8 +0x94 (six
// planes, the first two pulled in by 0.01) and the light's cone (8 planes from its fov +0x174 (TanF_26C680)
// through rays every pi/4 from pi/8, Sinf26C590 / Cosf26C3A0, turned by CallCurrentHandler14_24EC68 into +0x12C's
// space). What is left (CopyRecords12_2036C0) is put into the camera's screen (fp +0x20: x * 512, y * 448 about
// the centre (2048), z 65535 from the near / far planes +0x80 / +0x84) and the light's texture space (+0x130,
// divided by depth) and sent as a GS triangle fan (PacketBegin_1E73E8, PacketAddQword_1E7438: PRIM 0x55, TEX1,
// then ST, RGBAQ (0x80404040, Q) and XYZ2 per vertex; FlushPacket_1E7280) with the render states saved and set
// through RwRenderStateGet / Set (*0x730FEC / *0x730FE8) and put back.PS2RECOMP-QUIRK: the compares follow IEEE rules
// as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1436F0, DrawLightOnAtomic_1436F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t light = arg(ctx, 0), atomic = arg(ctx, 1);
    const Frame frame(ctx, 0x540);
    const uint32_t corners = frame.at(0), points = frame.at(0x30), poly = frame.at(0xF0), plane = frame.at(0x1C0);
    const uint32_t edge = frame.at(0x1D0), rays = frame.at(0x200), dirs = frame.at(0x260), screen = frame.at(0x2C0);
    const uint32_t texSpace = frame.at(0x380), saved = frame.at(0x440), texAt = frame.at(0x460);
    const uint32_t device = 0x730FD8u;
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    auto clip = [&](uint32_t by) { call(rdram, ctx, runtime, 0x203488u, {poly, by}); };
    auto qword = [&](uint32_t reg, uint64_t data) {
        setReg64(ctx, 5, data);
        call(rdram, ctx, runtime, 0x1E7438u, {reg});
    };

    uint32_t texture = g.ld32(light + 0x1B8);
    if (texture == 0)
    {
        retVoid(ctx);
        return;
    }
    if (g.ld32(0x338488u) != 0)
        texture = g.ld32(0x338488u);
    g.st32(texAt, texture);
    const uint32_t ltm = call(rdram, ctx, runtime, 0x226528u, {g.ld32(atomic + 4)});
    if ((g.ld32(atomic + 0x4C) & 2) != 0)
        call(rdram, ctx, runtime, 0x254B80u, {atomic});

    // one face of the bounding box, in the world
    const uint32_t box = call(rdram, ctx, runtime, 0x21B3A8u, {g.ld32(atomic + 0x18)});
    copy3(corners + 0x00, box + 4);
    g.stf(corners + 0x0C, g.ldf(box + 4));
    g.stf(corners + 0x10, g.ldf(box + 0x14));
    g.stf(corners + 0x14, g.ldf(box + 0xC));
    copy3(corners + 0x18, box + 0x10);
    g.stf(corners + 0x24, g.ldf(box + 0x10));
    g.stf(corners + 0x28, g.ldf(box + 8));
    g.stf(corners + 0x2C, g.ldf(box + 0x18));
    setReg64(ctx, 8, g.ldu64(box + 0x10)); // t0, t1: left from the copies
    setReg(ctx, 9, g.ld32(box + 0x18));
    call(rdram, ctx, runtime, 0x24EBE8u, {points, corners, 4, ltm});
    // the polygon to clip: four points, then the count at +0xC0
    for (uint32_t k = 0; k < 4; ++k)
        copy3(frame.at(0x1C0 + 0x10 * k), points + 0xC * k);
    g.st32(poly + 0xC0, 4);
    for (uint32_t k = 0; k < 4; ++k)
        copy3(poly + 0xC * k, frame.at(0x1C0 + 0x10 * k));

    // in front of the light
    const uint32_t at = g.ld32(light + 0x12C) + 0x20, from = g.ld32(light + 0x128) + 0x30;
    copy3(plane, at);
    {
        const float dx = FPU_MUL_S(g.ldf(plane), g.ldf(from)), dy = FPU_MUL_S(g.ldf(plane + 4), g.ldf(from + 4));
        const float d = FPU_ADD_S(FPU_ADD_S(dx, dy), FPU_MUL_S(g.ldf(plane + 8), g.ldf(from + 8)));
        g.stf(plane + 0xC, FPU_NEG_S(d));
    }
    clip(plane);
    // the camera frustum
    const uint32_t camera = g.ld32(0x730FC8u);
    g.st32(frame.at(0x464), dirs);
    for (uint32_t i = 0; i < 6; ++i)
    {
        const uint32_t p = camera + 0x94 + 0x14 * i;
        g.stf(edge + 0, FPU_NEG_S(g.ldf(p + 0)));
        g.stf(edge + 4, FPU_NEG_S(g.ldf(p + 4)));
        g.stf(edge + 8, FPU_NEG_S(g.ldf(p + 8)));
        g.stf(edge + 0xC, g.ldf(p + 0xC));
        if (i < 2)
            g.stf(edge + 0xC, FPU_SUB_S(g.ldf(p + 0xC), asFloat(0x3C23D70Au))); // 0.01
        clip(edge);
    }

    // the light's cone: 8 rays every pi/4 from pi/8, scaled to the edge of its fov
    float angle = asFloat(0x3EC90FDAu); // pi/8
    const float step = asFloat(0x3F490FDAu); // pi/4
    ctx->f[12] = angle;
    call(rdram, ctx, runtime, 0x26C3A0u); // Cosf
    const float toEdge = FPU_DIV_S(1.0f, ctx->f[0]);
    ctx->f[12] = g.ldf(light + 0x174);
    call(rdram, ctx, runtime, 0x26C680u); // TanF
    const float spread = FPU_MUL_S(ctx->f[0], toEdge);
    for (uint32_t i = 0; i < 8; ++i)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u); // Sinf
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u); // Cosf
        angle = FPU_SUB_S(angle, step);
        g.stf(rays + 0xC * i + 0, FPU_MUL_S(s, spread));
        g.stf(rays + 0xC * i + 4, FPU_MUL_S(ctx->f[0], spread));
        g.stf(rays + 0xC * i + 8, 1.0f);
    }
    call(rdram, ctx, runtime, 0x24EC68u, {g.ld32(frame.at(0x464)), rays, 8, g.ld32(light + 0x12C)});
    for (uint32_t i = 0; i < 8; ++i)
    {
        // the plane through the light and two neighbouring rays (a x b)
        const uint32_t a = dirs + 0xC * i, b = dirs + 0xC * ((i + 1) % 8);
        const float nx = FPU_SUB_S(FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 8)), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 4)));
        g.stf(edge + 0, nx);
        const float ny = FPU_SUB_S(FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 0)), FPU_MUL_S(g.ldf(a + 0), g.ldf(b + 8)));
        g.stf(edge + 4, ny);
        const float nz = FPU_SUB_S(FPU_MUL_S(g.ldf(a + 0), g.ldf(b + 4)), FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 0)));
        g.stf(edge + 8, nz);
        const uint32_t pos = g.ld32(light + 0x12C) + 0x30;
        const float d = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(nx, g.ldf(pos)), FPU_MUL_S(ny, g.ldf(pos + 4))),
                                  FPU_MUL_S(nz, g.ldf(pos + 8)));
        g.stf(edge + 0xC, FPU_NEG_S(d));
        clip(edge);
    }
    const int32_t count = static_cast<int32_t>(call(rdram, ctx, runtime, 0x2036C0u, {poly, points}));
    if (count == 0)
    {
        retVoid(ctx);
        return;
    }

    // render states: save, set
    static const uint32_t kStates[8] = {8, 6, 7, 9, 12, 20, 10, 11};
    for (uint32_t k = 0; k < 8; ++k)
        call(rdram, ctx, runtime, g.ld32(device + 0x14), {kStates[k], saved + 4 * k}); // RwRenderStateGet
    static const uint32_t kValues[8] = {0, 1, 2, 2, 1, 1, 2, 2};
    for (uint32_t k = 0; k < 8; ++k)
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {kStates[k], kValues[k]}); // RwRenderStateSet
    call(rdram, ctx, runtime, g.ld32(device + 0x10), {1, g.ld32(texAt)});

    // to the screen and to the light's texture space
    call(rdram, ctx, runtime, 0x24EBE8u, {screen, points, static_cast<uint32_t>(count), camera + 0x20});
    call(rdram, ctx, runtime, 0x24EBE8u, {texSpace, points, static_cast<uint32_t>(count), light + 0x130});
    const float nearInv = FPU_DIV_S(1.0f, g.ldf(camera + 0x80));
    const float farInv = FPU_DIV_S(1.0f, g.ldf(camera + 0x84));
    if (count > 0)
    {
        const float range = FPU_SUB_S(farInv, nearInv);
        for (int32_t k = 0; k < count; ++k)
        {
            const uint32_t v = screen + 0xC * k, t = texSpace + 0xC * k;
            const float rz = FPU_DIV_S(1.0f, g.ldf(v + 8));
            const float x = FPU_SUB_S(FPU_MUL_S(g.ldf(v), rz), 0.5f);
            const float depth = FPU_DIV_S(FPU_SUB_S(rz, nearInv), range);
            g.stf(v, FPU_MUL_S(x, 512.0f));
            g.stf(v + 8, FPU_MUL_S(FPU_SUB_S(1.0f, depth), asFloat(0x477FFF00u))); // 65535
            g.stf(v + 4, FPU_MUL_S(FPU_SUB_S(FPU_MUL_S(g.ldf(v + 4), rz), 0.5f), 448.0f));
            g.stf(v, FPU_ADD_S(g.ldf(v), 2048.0f));
            g.stf(v + 4, FPU_ADD_S(g.ldf(v + 4), 2048.0f));
            g.stf(t, FPU_MUL_S(g.ldf(t), rz));
            g.stf(t + 4, FPU_MUL_S(g.ldf(t + 4), rz));
            g.stf(t + 8, FPU_MUL_S(g.ldf(t + 8), rz));
        }
    }

    // the GS triangle fan
    call(rdram, ctx, runtime, 0x1E73E8u, {1});
    qword(0x00, 0x55);
    qword(0x14, 0x261);
    for (int32_t k = 0; k < count; ++k)
    {
        const uint32_t v = screen + 0xC * k, t = texSpace + 0xC * k;
        qword(0x02, static_cast<uint64_t>(g.ld32(t + 4)) << 32 | g.ld32(t));
        qword(0x01, static_cast<uint64_t>(g.ld32(t + 8)) << 32 | 0x80404040u);
        const int64_t z = cvtWS(g.ldf(v + 8));
        const int64_t y = cvtWS(FPU_MUL_S(g.ldf(v + 4), 16.0f));
        const int64_t x = cvtWS(FPU_MUL_S(g.ldf(v), 16.0f));
        qword(0x05, static_cast<uint64_t>(x) | static_cast<uint64_t>(y) << 16 | static_cast<uint64_t>(z) << 32);
    }
    call(rdram, ctx, runtime, 0x1E7280u, {0});
    for (uint32_t k = 0; k < 8; ++k)
        call(rdram, ctx, runtime, g.ld32(device + 0x10), {kStates[k], g.ld32(saved + 4 * k)});
    retVoid(ctx);
}
