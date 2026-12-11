// 0x11B380 StartShot_11B380(cam, shot): starts a camera shot. +0xA8 = shot and the shot state +0xAC..+0xEC is
// cleared. With a shot, its +0x5C goes to +0xB0 and its field of view +0x64 to SetFov_111B18 (0x111B18), and (unless
// +0xF0) cam's method +0x38 takes the shot's frame. When the shot has a target handle (+0x54) whose answer
// (NotifyAndRelease_1FF460 (0x1FF460)) is an object (+0xAC) farther than the distance at 0x338320 from the shot
// (GetPart40_13C330 (0x13C330)), the distance (+0xC0) and direction (+0xB4, Vec3Normalize_24EA20 (0x24EA20)) to it
// are
// kept, and both frames' rotations (orthonormalised, OrthonormalizeMatrixCall_24B6F0 (0x24B6F0); as quaternions +0xC8
// /
// +0xD8, MatrixToQuat293348_293348 (0x293348)) give the turn angle +0xE8 (twice acos of their dot, kept to -1..1) and
// 1 / sin of it (+0xEC, 1 when 0) for slerping. Last the shot's event (+0x4C) is queued (QueueEntry702898_1FF098
// (0x1FF098) in +0x38).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11B380, StartShot_11B380, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), shot = arg(ctx, 1);
    const Frame frame(ctx, 0x100);
    const uint32_t msg = frame.at(0), gap = frame.at(0x10), from = frame.at(0x20), to = frame.at(0x60);
    const uint32_t lowest = frame.at(0xA0), cosine = frame.at(0xA4), highest = frame.at(0xA8);
    g.st32(cam + 0xA8, shot);
    for (uint32_t o = 0xAC; o <= 0xEC; o += 4)
        g.st32(cam + o, 0);
    if (shot == 0)
    {
        retVoid(ctx);
        return;
    }
    g.stf(cam + 0xB0, g.ldf(shot + 0x5C));
    ctx->f[12] = g.ldf(shot + 0x64);
    call(rdram, ctx, runtime, 0x111B18u, {cam, shot});
    if (g.ld32(cam + 0xF0) == 0)
    {
        // cam's method +0x38 with the shot's frame (the game has the method in a2)
        const uint32_t vtable = g.ld32(cam + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x38));
        const uint32_t method = g.ld32(vtable + 0x3C);
        setReg(ctx, 2, g.ld32(cam + 0xA8));
        setReg(ctx, 3, vtable);
        setReg(ctx, 6, method);
        call(rdram, ctx, runtime, method, {cam + delta, g.ld32(g.ld32(cam + 0xA8) + 0x40) + 0x10});
    }
    const float zero = 0.0f, one = 1.0f;
    uint32_t queued;
    do
    {
        const uint32_t handle = g.ld32(g.ld32(cam + 0xA8) + 0x54);
        if (handle == 0)
            break;
        g.st32(msg, handle);
        g.st32(msg + 4, 0);
        if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {msg});
        const uint32_t target = g.ld32(msg + 4);
        g.st32(cam + 0xAC, target);
        if (target == 0)
            break;
        setReg(ctx, 4, target);
        for (uint32_t c = 0; c < 0xC; c += 4)
        {
            const uint32_t there = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cam + 0xAC)});
            const uint32_t here = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(cam + 0xA8)});
            g.stf(gap + c, FPU_SUB_S(g.ldf(there + c), g.ldf(here + c)));
        }
        call(rdram, ctx, runtime, 0x24EAA0u, {gap});
        const float dist = ctx->f[0];
        ctx->f[0] = g.ldf(0x338320u);
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], dist)))
            break;
        g.stf(cam + 0xC0, dist);
        call(rdram, ctx, runtime, 0x24EA20u, {cam + 0xB4, gap});
        // both frames' matrices, the shot's without its position
        const uint32_t sf = g.ld32(g.ld32(cam + 0xA8) + 0x40), tf = g.ld32(g.ld32(cam + 0xAC) + 0x40);
        for (uint32_t c = 0; c < 0x40; c += 8)
        {
            g.stu64(from + c, g.ldu64(sf + 0x10 + c));
            g.stu64(to + c, g.ldu64(tf + 0x10 + c));
        }
        setReg64(ctx, 6, g.ldu64(tf + 0x38));
        setReg64(ctx, 7, g.ldu64(tf + 0x40));
        setReg64(ctx, 8, g.ldu64(tf + 0x48));
        setReg64(ctx, 9, g.ldu64(sf + 0x48));
        g.st32(from + 0x30, 0);
        g.st32(from + 0x34, 0);
        g.st32(from + 0x38, 0);
        call(rdram, ctx, runtime, 0x24B6F0u, {from, from});
        call(rdram, ctx, runtime, 0x24B6F0u, {to, to});
        call(rdram, ctx, runtime, 0x293348u, {cam + 0xC8, from});
        call(rdram, ctx, runtime, 0x293348u, {cam + 0xD8, to});
        const float ww = FPU_MUL_S(g.ldf(cam + 0xD4), g.ldf(cam + 0xE4));
        const float xx = FPU_MUL_S(g.ldf(cam + 0xC8), g.ldf(cam + 0xD8));
        const float yy = FPU_MUL_S(g.ldf(cam + 0xCC), g.ldf(cam + 0xDC));
        const float zz = FPU_MUL_S(g.ldf(cam + 0xD0), g.ldf(cam + 0xE0));
        const float dot = FPU_ADD_S(FPU_ADD_S(FPU_ADD_S(ww, xx), yy), zz);
        g.stf(highest, one);
        g.stf(lowest, -1.0f);
        g.stf(cosine, dot);
        // kept to -1..1 by picking the bound's address, as std::max / std::min do
        const uint32_t atLeast = setCC(ctx, FPU_C_LT_S(-1.0f, dot)) ? cosine : lowest;
        const uint32_t atMost = setCC(ctx, FPU_C_LT_S(g.ldf(atLeast), one)) ? atLeast : highest;
        ctx->f[12] = g.ldf(atMost);
        call(rdram, ctx, runtime, 0x26CC80u);
        const float turn = FPU_ADD_S(ctx->f[0], ctx->f[0]);
        g.stf(cam + 0xE8, turn);
        ctx->f[12] = turn;
        call(rdram, ctx, runtime, 0x26C590u);
        const float s = ctx->f[0];
        g.stf(cam + 0xEC, one);
        ctx->f[0] = zero;
        if (!setCC(ctx, FPU_C_EQ_S(s, zero)))
        {
            ctx->f[0] = FPU_DIV_S(one, s);
            g.stf(cam + 0xEC, ctx->f[0]);
        }
    } while (false);
    queued = g.ld32(g.ld32(cam + 0xA8) + 0x4C);
    if (queued == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(msg, queued);
    g.st32(msg + 4, 0);
    call(rdram, ctx, runtime, 0x1FF098u, {cam + 0x38, msg, 0});
    retVoid(ctx);
}
