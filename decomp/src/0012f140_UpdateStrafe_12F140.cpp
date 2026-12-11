// 0x12F140 UpdateStrafe_12F140(obj, f12 = dt): the player's move direction and strafing. With flag 0x2000 of the
// animation's +0x83C and a lock-on target (+0x153C), or flag 0x4 and a target (+0x1538), the flat way to it from the
// player (GetPart40Vec40_13C308, GetPart40_13C330, normalised with Dot3_1190B0 and the square root) goes to +0x1880
// and
// +0xCE0 with +0x18D8 = 1 (the second also sets the slot at +0x15C8; GetOrAddNamedSlot1_19FF28). With stick input
// (+0x1940 > 0) the move +0x18A0 = the camera's forward and side (method 0x1F8) times +0x193C and +0x1938, normalised
// (+0x18C0 = their negatives), and it is the way too when there was no target. With flag 0x4 and input above 0.1 the
// strafe slots +0x1600 / +0x1608 (SetEntryValueByName_1A00B8) get +-1 by whichever of the move's dots with the
// frame's
// forward and side rows (+0x40) is larger (forward only, without a target); else both 0. The run slot +0x1618 gets
// the
// move's dot with the facing (GetPart30_13C3C0) times the input, or 0 once that has stayed above 0.1 for longer than
// +0x1954 (counted in +0x1950). With flag 0x100 +0x1600 gets that speed too, the way becomes +0x1890 and the move
// turns
// to it (or away from it when they point apart).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s
// does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x12F140, UpdateStrafe_12F140, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xC0);
    const uint32_t ahead = frame.at(0), side = frame.at(0x10), sum = frame.at(0x30);
    const uint32_t anim = obj + 0x320, way = obj + 0x1880, move = obj + 0x18A0;
    auto copy3 = [&](uint32_t dst, uint32_t src) {
        g.stu64(dst, g.ldu64(src));
        g.st32(dst + 8, g.ld32(src + 8));
    };
    // v normalised in place (a zero one stays zero)
    auto normalise = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), scale));
    };
    // the flat way from the player to a target
    auto wayTo = [&](uint32_t target) {
        call(rdram, ctx, runtime, 0x13C308u, {target + 0x40, way});
        const uint32_t at = call(rdram, ctx, runtime, 0x13C330u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(way + o, FPU_SUB_S(g.ldf(way + o), g.ldf(at + o)));
        g.st32(way + 4, 0);
        normalise(way);
    };
    auto setValue = [&](uint32_t name, float value) {
        ctx->f[12] = value;
        call(rdram, ctx, runtime, 0x1A00B8u, {anim, name});
    };
    // the move's dot with the facing, times the input
    auto speed = [&]() {
        const uint32_t facing = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
        const float x = FPU_MUL_S(g.ldf(move + 0), g.ldf(facing + 0)), y = FPU_MUL_S(g.ldf(move + 4), g.ldf(facing + 4));
        const float dot = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(move + 8), g.ldf(facing + 8)));
        return FPU_MUL_S(dot, g.ldf(obj + 0x1940));
    };

    call(rdram, ctx, runtime, 0x19FF28u, {anim, obj + 0x15C8, 0u});
    g.st32(obj + 0x18D8, 0);
    const uint32_t flags = g.ld32(anim + 0x83C);
    const bool strafing = (flags >> 2) & 1;
    if (((flags >> 13) & 1) != 0 && g.ld32(obj + 0x153C) != 0)
    {
        wayTo(g.ld32(obj + 0x153C));
        copy3(obj + 0xCE0, way);
        g.st32(obj + 0x18D8, 1);
    }
    else if (strafing && g.ld32(obj + 0x1538) != 0)
    {
        wayTo(g.ld32(obj + 0x1538));
        g.st32(obj + 0x18D8, 1);
        copy3(obj + 0xCE0, way);
        call(rdram, ctx, runtime, 0x19FF28u, {anim, obj + 0x15C8, 1u});
    }

    // the move from the stick
    if (setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(obj + 0x1940))))
    {
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x1F8));
        call(rdram, ctx, runtime, g.ld32(vtable + 0x1FC), {obj + delta, ahead, side});
        const float ky = g.ldf(obj + 0x193C);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(ahead + o, FPU_MUL_S(g.ldf(ahead + o), ky));
        const float kx = g.ldf(obj + 0x1938);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(side + o, FPU_MUL_S(g.ldf(side + o), kx));
        g.stf(obj + 0x18C0, FPU_NEG_S(kx));
        g.stf(obj + 0x18C4, 0.0f);
        g.stf(obj + 0x18C8, FPU_NEG_S(ky));
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(sum + o, FPU_ADD_S(g.ldf(ahead + o), g.ldf(side + o)));
        copy3(frame.at(0x20), sum);
        copy3(move, frame.at(0x20));
        normalise(move);
        if (g.ld32(obj + 0x18D8) == 0)
            copy3(way, move);
    }
    g.st32(obj + 0x1A5C, 0);
    g.st32(obj + 0x1A60, 0);

    // strafing: +-1 on the larger of forward and side
    const uint32_t strafeAhead = obj + 0x1600, strafeSide = obj + 0x1608;
    if (strafing && setCC(ctx, FPU_C_LT_S(asFloat(0x3DCCCCCDu), g.ldf(obj + 0x1940))))
    {
        float across, along;
        if (g.ld32(obj + 0x1538) == 0)
        {
            across = g.ldf(obj + 0x1A5C);
            along = 1.0f;
        }
        else
        {
            const uint32_t m = g.ld32(obj + 0x40);
            const float mx = g.ldf(move + 0), my = g.ldf(move + 4), mz = g.ldf(move + 8);
            across = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(mx, g.ldf(m + 0x10)), FPU_MUL_S(my, g.ldf(m + 0x14))),
                               FPU_MUL_S(mz, g.ldf(m + 0x18)));
            along = FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(mx, g.ldf(m + 0x30)), FPU_MUL_S(my, g.ldf(m + 0x34))),
                              FPU_MUL_S(mz, g.ldf(m + 0x38)));
        }
        if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(across), FPU_ABS_S(along))))
        {
            const float sign = setCC(ctx, FPU_C_LT_S(0.0f, along)) ? 1.0f : -1.0f;
            setValue(strafeAhead, sign);
            setValue(strafeSide, 0.0f);
            g.stf(obj + 0x1A5C, sign);
            g.stf(obj + 0x1A60, 0.0f);
        }
        else
        {
            const float sign = setCC(ctx, FPU_C_LT_S(0.0f, across)) ? -1.0f : 1.0f;
            setValue(strafeAhead, 0.0f);
            setValue(strafeSide, sign);
            g.stf(obj + 0x1A60, sign);
            g.stf(obj + 0x1A5C, 0.0f);
        }
    }
    else
    {
        setValue(strafeAhead, 0.0f);
        setValue(strafeSide, 0.0f);
    }

    // running: the speed, or 0 once it has run longer than +0x1954
    float run = speed();
    if (setCC(ctx, FPU_C_LT_S(asFloat(0x3DCCCCCDu), run)))
        g.stf(obj + 0x1950, FPU_ADD_S(g.ldf(obj + 0x1950), dt));
    else
        g.st32(obj + 0x1950, 0);
    if (setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x1954), g.ldf(obj + 0x1950))))
        run = 0.0f;
    setValue(obj + 0x1618, run);
    if (((g.ld32(anim + 0x83C) >> 8) & 1) == 0)
    {
        setReg(ctx, 2, 0);
        retVoid(ctx);
        return;
    }
    setValue(strafeAhead, speed());
    // the way becomes +0x1890; the move turns to it, or away from it when they point apart
    copy3(way, obj + 0x1890);
    const float wx = g.ldf(way + 0);
    const float xy = FPU_ADD_S(FPU_MUL_S(wx, g.ldf(move + 0)), FPU_MUL_S(g.ldf(way + 4), g.ldf(move + 4)));
    ctx->f[0] = FPU_MUL_S(g.ldf(way + 8), g.ldf(move + 8));
    if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_ADD_S(xy, ctx->f[0]))))
    {
        copy3(move, way);
        setReg(ctx, 2, way);
    }
    else
    {
        g.stf(side + 0, FPU_NEG_S(wx));
        g.stf(side + 4, FPU_NEG_S(g.ldf(way + 4)));
        ctx->f[0] = FPU_NEG_S(g.ldf(way + 8));
        g.stf(side + 8, ctx->f[0]);
        copy3(ahead, side);
        copy3(move, ahead);
        setReg(ctx, 2, g.ld32(ahead + 8));
    }
    retVoid(ctx);
}
