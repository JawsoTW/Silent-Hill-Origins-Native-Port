// 0x117448 PlaceFromBody_117448(cam, body): moves the camera's point (+0xD4, and its copies +0xE0 / +0xEC) to a body
// (+0 point, +0xC velocity, +0x34 flags) while the camera is on (+0x2B0) and not held (+0x25C). The point is the
// body's,
// led by its velocity times +0x9C when +0xA0 is set and the body moves (flag 2), and by camera mode (+0x1E4): mode 0
// puts
// it 3 velocities back; mode 1 lifts the target by +0x94 and walks to it from the point and from one velocity back
// (_115C08 (0x115C08) with 0 then 1, then _1163D8 (0x1163D8)), with the angle +0x254 = 90 and +0x1E0 = 1; mode 2
// (unless
// +0x258) lifts the point by +0x94 and walks with the velocity (_115360 (0x115360)). Returns what the game leaves in
// v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x117448, PlaceFromBody_117448, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), body = arg(ctx, 1);
    const Frame frame(ctx, 0x70);
    const uint32_t at = frame.at(0), target = frame.at(0x10);
    if (g.ld32(cam + 0x2B0) == 0)
    {
        ret(ctx, 0);
        return;
    }
    if (g.ld32(cam + 0x25C) != 0)
    {
        ret(ctx, g.ld32(cam + 0x25C));
        return;
    }
    // the body's point, led by its velocity when the camera leads and the body moves
    auto lead = [&](uint32_t p) {
        if (g.ld32(cam + 0xA0) != 0 && (g.ld8(body + 0x34) & 2) != 0)
        {
            const float k = g.ldf(cam + 0x9C);
            for (uint32_t c = 0; c < 0xC; c += 4)
                g.stf(p + c, FPU_ADD_S(g.ldf(p + c), FPU_MUL_S(g.ldf(body + 0xC + c), k)));
        }
    };
    auto copy3 = [&](uint32_t to, uint32_t from) {
        g.stu64(to, g.ldu64(from));
        g.st32(to + 8, g.ld32(from + 8));
    };
    const int32_t mode = static_cast<int32_t>(g.ld32(cam + 0x1E4));
    const uint32_t point = cam + 0xD4;
    if (mode == 0)
    {
        copy3(at, body);
        lead(at);
        copy3(point, at);
        const float back = -3.0f;
        for (uint32_t c = 0; c < 0xC; c += 4)
        {
            ctx->f[0] = FPU_MUL_S(g.ldf(body + 0xC + c), back);
            g.stf(point + c, FPU_ADD_S(g.ldf(point + c), ctx->f[0]));
        }
        setReg64(ctx, 2, static_cast<uint64_t>(g.ld32(at + 4)) << 32 | g.ld32(at));
        retVoid(ctx);
        return;
    }
    if (mode == 1)
    {
        copy3(at, body);
        copy3(target, body);
        lead(target);
        g.stf(target + 4, FPU_ADD_S(g.ldf(target + 4), g.ldf(cam + 0x94)));
        call(rdram, ctx, runtime, 0x115C08u, {cam, point, target, at, 0});
        for (uint32_t c = 0; c < 0xC; c += 4)
            g.stf(at + c, FPU_ADD_S(g.ldf(at + c), FPU_NEG_S(g.ldf(body + 0xC + c))));
        call(rdram, ctx, runtime, 0x115C08u, {cam, point, target, at, 1});
        call(rdram, ctx, runtime, 0x1163D8u, {cam, point, target});
        copy3(cam + 0xE0, point);
        copy3(cam + 0xEC, cam + 0xE0);
        ctx->f[0] = 90.0f;
        ctx->f[1] = 1.0f;
        g.stf(cam + 0x254, ctx->f[0]);
        g.stf(cam + 0x1E0, ctx->f[1]);
        ret(ctx, g.ld32(cam + 0xDC));
        return;
    }
    if (mode != 2)
    {
        ret(ctx, mode < 2 ? 1u : 2u);
        return;
    }
    if (g.ld32(cam + 0x258) != 0)
    {
        ret(ctx, g.ld32(cam + 0x258));
        return;
    }
    copy3(at, body);
    lead(at);
    g.stf(at + 4, FPU_ADD_S(g.ldf(at + 4), g.ldf(cam + 0x94)));
    call(rdram, ctx, runtime, 0x115360u, {cam, point, at, body + 0xC});
    copy3(cam + 0xE0, point);
    copy3(cam + 0xEC, cam + 0xE0);
    retVoid(ctx);
}
