// 0x114098 BlendCameras_114098(cam, arg, f12 = dt): blends between the two cameras at +0xE0 (A) and +0xE4 (B).
// The blend *0x338314 runs toward 1 (A) while *0x33831C is set, else toward 0, by 2 * dt * +0xE8, and jumps to the
// end
// when it gets there or +0xF0 asks (then cleared); *0x338318 = (sin(pi * (blend - 0.5)) + 1) / 2 (Sinf26C590_26C590).
// Both cameras update (method 0x40 of the vtable at their +0x34, with arg and dt); +0x58 and +0x54 are blended. At 0
// or 1 the matrix at +0x40 is B's or A's (rows +0x10 .. +0x4F); between, the position and the forward row (+0x30) are
// blended (+0xF0 = 1 if A's and B's forward rows point more than 120 degrees apart) and normalised
// (Vec3Normalize_24EA20),
// the up row (+0x20) blended too, or (0, 1, 0) with +0xF4, and the side (+0x10) and up rows rebuilt from them by
// cross
// products. Then a sound handle (*0x6CBDA8) is let go (NotifyAndRelease_1FF460) unless it is *0x701A70 or empty,
// +0xFC
// counts down by dt (not below 0) and +0xF8 = 0. (Code after that, run only if *0x33831C changed in between, tells
// the
// camera being blended to with method 0x48 when +0xEC and sets +0xFC = 0.5.) Gives back *0x33831C.PS2RECOMP-QUIRK:
// the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x114098, BlendCameras_114098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t cam = arg(ctx, 0), info = arg(ctx, 1);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xE0);
    const uint32_t camA = g.ld32(cam + 0xE0);
    if (camA == 0 || g.ld32(cam + 0xE4) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    const uint32_t blendAt = 0x338314u, easedAt = 0x338318u, towardAAt = 0x33831Cu;
    // a camera's method at slot of the vtable at its +0x34, with (arg, dt)
    auto method = [&](uint32_t camera, uint32_t slot) {
        const uint32_t vtable = g.ld32(camera + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        setReg(ctx, 6, camera); // a2: left from finding the method
        ctx->f[12] = dt;
        call(rdram, ctx, runtime, g.ld32(vtable + slot + 4), {camera + delta, info});
    };
    auto lerp = [&](float a, float b, float w) { return FPU_ADD_S(FPU_MUL_S(FPU_SUB_S(a, b), w), b); };
    // dst = p x q
    auto cross = [&](uint32_t dst, uint32_t p, uint32_t q) {
        g.stf(dst + 0, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 8)), FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 4))));
        g.stf(dst + 4, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 8), g.ldf(q + 0)), FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 8))));
        g.stf(dst + 8, FPU_SUB_S(FPU_MUL_S(g.ldf(p + 0), g.ldf(q + 4)), FPU_MUL_S(g.ldf(p + 4), g.ldf(q + 0))));
    };

    // run the blend toward its end
    const float step = FPU_MUL_S(dt, g.ldf(cam + 0xE8));
    bool atEnd;
    float end;
    if (g.ld32(towardAAt) != 0)
    {
        end = 1.0f;
        g.stf(blendAt, FPU_ADD_S(g.ldf(blendAt), FPU_ADD_S(step, step)));
        atEnd = setCC(ctx, FPU_C_LT_S(end, g.ldf(blendAt)));
    }
    else
    {
        end = 0.0f;
        g.stf(blendAt, FPU_SUB_S(g.ldf(blendAt), FPU_ADD_S(step, step)));
        atEnd = setCC(ctx, FPU_C_LT_S(g.ldf(blendAt), end));
    }
    if (atEnd || g.ld32(cam + 0xF0) != 0)
        g.stf(blendAt, end);
    g.st32(cam + 0xF0, 0);
    ctx->f[12] = FPU_MUL_S(FPU_SUB_S(g.ldf(blendAt), 0.5f), asFloat(0x40490FDBu)); // pi
    call(rdram, ctx, runtime, 0x26C590u);
    g.stf(easedAt, FPU_MUL_S(FPU_ADD_S(ctx->f[0], 1.0f), 0.5f));

    const uint32_t camB = g.ld32(cam + 0xE4);
    method(camB, 0x40);
    method(g.ld32(cam + 0xE0), 0x40);
    const uint32_t a = g.ld32(cam + 0xE0), b = g.ld32(cam + 0xE4);
    g.stf(cam + 0x58, lerp(g.ldf(a + 0x58), g.ldf(b + 0x58), g.ldf(easedAt)));
    g.stf(cam + 0x54, lerp(g.ldf(a + 0x54), g.ldf(b + 0x54), g.ldf(easedAt)));
    const float w = g.ldf(easedAt);
    const bool allB = setCC(ctx, FPU_C_LE_S(w, 0.0f));
    if (allB || setCC(ctx, FPU_C_LE_S(1.0f, w)))
    {
        // all one camera: its matrix rows as they are
        const uint32_t src = g.ld32((allB ? b : a) + 0x40), dst = g.ld32(cam + 0x40);
        for (uint32_t o = 0x10; o < 0x50; o += 8)
            g.stu64(dst + o, g.ldu64(src + o));
        setReg64(ctx, 7, g.ldu64(src + 0x40)); // a3: left from the copy
    }
    else
    {
        const uint32_t mb = g.ld32(b + 0x40), ma = g.ld32(a + 0x40), dst = g.ld32(cam + 0x40);
        const uint32_t side = dst + 0x10, up = dst + 0x20, ahead = dst + 0x30;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dst + 0x40 + o, lerp(g.ldf(ma + 0x40 + o), g.ldf(mb + 0x40 + o), w));
        // facing more than 120 degrees apart: snap next time
        const float fx = FPU_MUL_S(g.ldf(mb + 0x30), g.ldf(ma + 0x30));
        const float fy = FPU_MUL_S(g.ldf(mb + 0x34), g.ldf(ma + 0x34));
        const float facing = FPU_ADD_S(FPU_ADD_S(fx, fy), FPU_MUL_S(g.ldf(mb + 0x38), g.ldf(ma + 0x38)));
        if (setCC(ctx, FPU_C_LT_S(facing, -0.5f)))
            g.st32(cam + 0xF0, 1);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(ahead + o, lerp(g.ldf(ma + 0x30 + o), g.ldf(mb + 0x30 + o), g.ldf(easedAt)));
        call(rdram, ctx, runtime, 0x24EA20u, {ahead, ahead});
        if (g.ld32(cam + 0xF4) != 0)
        {
            g.stf(up + 0, 0.0f);
            g.stf(up + 4, 1.0f);
            g.stf(up + 8, 0.0f);
        }
        else
        {
            const float wu = g.ldf(easedAt);
            for (uint32_t o = 0; o < 12; o += 4)
                g.stf(up + o, lerp(g.ldf(ma + 0x20 + o), g.ldf(mb + 0x20 + o), wu));
        }
        cross(side, up, ahead);
        call(rdram, ctx, runtime, 0x24EA20u, {side, side});
        cross(up, ahead, side);
    }

    // let go of the sound handle
    const uint32_t handle = g.ld32(0x6CBDA8u);
    g.st32(frame.at(0), handle);
    g.st32(frame.at(4), 0);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {frame.at(0)});
    const float wait = FPU_SUB_S(g.ldf(cam + 0xFC), dt);
    const uint32_t towardA = g.ld32(towardAAt);
    g.stf(cam + 0xFC, wait);
    if (setCC(ctx, FPU_C_LT_S(wait, 0.0f)))
        g.stf(cam + 0xFC, 0.0f);
    ctx->f[0] = wait;
    setReg(ctx, 2, g.ld32(towardAAt));
    if (towardA != g.ld32(towardAAt))
    {
        g.st32(towardAAt, towardA);
        if (g.ld32(cam + 0xEC) != 0)
            method(g.ld32(cam + (towardA != 0 ? 0xE0 : 0xE4)), 0x48);
        g.st32(cam + 0xF8, 1);
        ctx->f[0] = 0.5f;
        g.stf(cam + 0xFC, 0.5f);
        setReg(ctx, 2, 1);
    }
    g.st32(cam + 0xF8, 0);
    retVoid(ctx);
}
