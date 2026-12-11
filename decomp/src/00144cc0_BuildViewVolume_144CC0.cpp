// 0x144CC0 BuildViewVolume_144CC0(cam): builds the camera's view volume as a mesh in a builder on the stack
// (ResetBuffers_1F2330 (0x1F2330) ... DtorKeepMaxima_33E954_1F2360 (0x1F2360, 2)): an 8-sided cone from the camera
// position (the matrix at +0x12C, position +0x30) out to 20 units, its width from the angle at +0x174
// (TanF_26C680 (0x26C680) / Cosf26C3A0_26C3A0 (0x26C3A0) of pi/8, Sinf26C590_26C590 (0x26C590)), its 8 rim points
// moved
// by the camera matrix (ModuleHookC_24EBE8 (0x24EBE8)) and added as vertices (FindNearOr1F24F8_1F2460 (0x1F2460)), 8
// side faces and the rim as one face (TakeBlock1D10_1F2608 (0x1F2608), AddUnique_1F2558_1F2280 (0x1F2280)); then cut
// by
// planes (0x1F1C98): the near plane (the matrix's "at" through the point at +0x128 +0x30), the 6 planes whose normals
// are
// at 0x690DB8 and distances at the room's (0x33870C +0xC) +0x114, each pushed out by 0.05, and the 6 planes of the
// view
// at 0x730FC8 +0x94 (0x14 apart) turned around, the first two pulled in by 0.01. BuildMesh_1F18B8_1F18B8 (0x1F18B8)
// writes the result (0x6B55C8, 0x3384C0, 0x6BE268, 0x3384C4). Then +0x1C4 is cleared when +0x1D0 is set, else
// +0x1A8.PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not
// 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x144CC0, BuildViewVolume_144CC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0);
    const Frame frame(ctx, 0x2960);
    const uint32_t mesh = frame.at(0);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    call(rdram, ctx, runtime, 0x1F2330u, {mesh});
    const float kEighth = asFloat(0x3EC90FDAu), kQuarter = asFloat(0x3F490FDAu), kFar = 20.0f;
    // the rim's radius at 20 units: tan(the angle) / cos(pi/8) * 20
    ctx->f[12] = kEighth;
    call(rdram, ctx, runtime, 0x26C3A0u);
    if (ctx->f[0] == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float invCos = FPU_DIV_S(1.0f, ctx->f[0]);
    ctx->f[12] = g.ldf(cam + 0x174);
    call(rdram, ctx, runtime, 0x26C680u);
    const float radius = FPU_MUL_S(FPU_MUL_S(ctx->f[0], invCos), kFar);
    // 8 rim points, from pi/8 on in steps of -pi/4
    const uint32_t rim = frame.at(0x2730), moved = frame.at(0x2790), ids = frame.at(0x27F0);
    float angle = kEighth;
    for (uint32_t i = 0; i < 8; ++i)
    {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u);
        const float s = ctx->f[0];
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u);
        const float c = ctx->f[0];
        angle = FPU_SUB_S(angle, kQuarter);
        g.stf(rim + 12 * i + 0, FPU_MUL_S(s, radius));
        g.stf(rim + 12 * i + 4, FPU_MUL_S(c, radius));
        g.stf(rim + 12 * i + 8, kFar);
    }
    call(rdram, ctx, runtime, 0x24EBE8u, {moved, rim, 8, g.ld32(cam + 0x12C)});
    const uint32_t apex = call(rdram, ctx, runtime, 0x1F2460u, {mesh, g.ld32(cam + 0x12C) + 0x30});
    for (uint32_t i = 0; i < 8; ++i)
        g.st32(ids + 4 * i, call(rdram, ctx, runtime, 0x1F2460u, {mesh, moved + 12 * i}));
    // the sides: apex, rim i, rim i + 1
    for (int32_t i = 0; i < 8; ++i)
    {
        const int32_t next = (i + 1) % 8;
        const uint32_t face = call(rdram, ctx, runtime, 0x1F2608u, {mesh});
        call(rdram, ctx, runtime, 0x1F2280u, {face, apex, g.ld32(ids + 4 * i)});
        call(rdram, ctx, runtime, 0x1F2280u, {face, g.ld32(ids + 4 * i), g.ld32(ids + 4 * next)});
        call(rdram, ctx, runtime, 0x1F2280u, {face, g.ld32(ids + 4 * next), apex});
    }
    // the far end: the rim backwards
    const uint32_t end = call(rdram, ctx, runtime, 0x1F2608u, {mesh});
    for (int32_t i = 7; i >= 0; --i)
    {
        const int32_t prev = i - 1 >= 0 ? i - 1 : 7;
        call(rdram, ctx, runtime, 0x1F2280u, {end, g.ld32(ids + 4 * i), g.ld32(ids + 4 * prev)});
    }
    // the near plane: the camera's "at" through the point at +0x128 +0x30
    const uint32_t nearPlane = frame.at(0x2810), plane = frame.at(0x2820), pushed = frame.at(0x2870);
    g.st32(frame.at(0x2880), nearPlane);
    g.st32(frame.at(0x2884), plane);
    {
        const uint32_t m = g.ld32(cam + 0x12C), from = g.ld32(cam + 0x128);
        copy3(nearPlane, m + 0x20);
        setReg(ctx, 7, g.ld32(m + 0x28)); // a3: left by the copy
        const float px = g.ldf(from + 0x30), py = g.ldf(from + 0x34), pz = g.ldf(from + 0x38);
        const float xy = FPU_ADD_S(FPU_MUL_S(g.ldf(nearPlane + 0), px), FPU_MUL_S(g.ldf(nearPlane + 4), py));
        const float d = FPU_ADD_S(xy, FPU_MUL_S(g.ldf(nearPlane + 8), pz));
        g.stf(nearPlane + 0xC, FPU_NEG_S(d));
        call(rdram, ctx, runtime, 0x1F1C98u, {mesh, g.ld32(frame.at(0x2880)), 0});
    }
    // the room's 6 planes, each pushed out by 0.05
    const uint32_t room = g.ld32(g.ld32(0x33870Cu) + 0xC);
    if (room != 0)
    {
        // 0x48 bytes of normals (0x690DB8 is 8-byte aligned, so the original's unaligned copy never runs)
        const uint32_t normals = 0x690DB8u, to = g.ld32(frame.at(0x2884));
        for (uint32_t o = 0; o < 0x48; o += 8)
            g.st64(to + o, g.ld64(normals + o));
        setReg64(ctx, 7, g.ld64(normals + 0x28)); // a3: left by the copy
        const uint32_t dist = room + 0x114;
        for (uint32_t k = 0; k < 6; ++k)
        {
            copy3(pushed, plane + 12 * k);
            setReg64(ctx, 8, g.ld64(pushed)); // t0 / t1: left by the copy
            setReg(ctx, 9, g.ld32(pushed + 8));
            g.stf(pushed + 0xC, FPU_ADD_S(g.ldf(dist + 4 * k), asFloat(0x3D4CCCCDu)));
            call(rdram, ctx, runtime, 0x1F1C98u, {mesh, pushed, 0});
        }
    }
    // the view's 6 planes turned around, the first two pulled in by 0.01
    const uint32_t view = g.ld32(0x730FC8u) + 0x94;
    for (uint32_t k = 0; k < 6; ++k)
    {
        const uint32_t from = view + 0x14 * k;
        g.stf(plane + 0x0, FPU_NEG_S(g.ldf(from + 0x0)));
        g.stf(plane + 0x4, FPU_NEG_S(g.ldf(from + 0x4)));
        g.stf(plane + 0x8, FPU_NEG_S(g.ldf(from + 0x8)));
        const float d = g.ldf(from + 0xC);
        g.stf(plane + 0xC, d);
        if (k < 2)
            g.stf(plane + 0xC, FPU_SUB_S(d, asFloat(0x3C23D70Au)));
        call(rdram, ctx, runtime, 0x1F1C98u, {mesh, g.ld32(frame.at(0x2884)), 0});
    }
    call(rdram, ctx, runtime, 0x1F18B8u, {mesh, 0x6B55C8u, 0x3384C0u, 0x6BE268u, 0x3384C4u});
    if (g.ld32(cam + 0x1D0) != 0)
        g.st32(cam + 0x1C4, 0);
    else
        g.st32(cam + 0x1A8, 0);
    call(rdram, ctx, runtime, 0x1F2360u, {mesh, 2});
    retVoid(ctx);
}
