// 0x1488B0 UpdateTurning_1488B0(obj, f12 = dt): turns a turning object (a door, a wheel). State +0x180: 2 waits out
// +0x188 and goes back to 1; 1 turns the angle +0x134 by +0x120 turns a second (360 degrees) times dt in the
// direction
// +0x184. With +0x110 the angle wraps around 0..360; else it stops at +0x138, and once within 0.1 of it either ends
// (no
// +0x10C: the link +0xF8 told when +0xFE > 0, NotifyAndRelease_1FF460 (0x1FF460) on {link, obj}, then
// InitPart38State3_149330 (0x149330)) or turns round (+0x10C: toward +0x114 it heads back to 0 telling +0xF8, waiting
// +0x11C; else it heads to +0x114 telling +0x100 when +0x106 > 0, waiting +0x118). Then the start matrix +0x140 is
// turned by the angle about the axis +0x128 around the pivot's position (GetPart40_13C330 (0x13C330) of +0x124,
// MatrixRotate24B8C8_24B8C8 (0x24B8C8), kind 2): with +0x108 only the object's position moves (GetPart40 of obj),
// else
// the whole matrix goes into the frame (+0x40 +0x10); then ClearFlags20003_24B650 (0x24B650) and
// LinkIntoList731084_2264B8
// (0x2264B8) on the frame. Returns 1 for states below 2, 2 for others not 1.PS2RECOMP-QUIRK: the compares follow IEEE
// rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1488B0, UpdateTurning_1488B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x70);
    const int32_t state = static_cast<int32_t>(g.ld32(obj + 0x180));
    if (state != 1)
    {
        if (state < 2)
        {
            ret(ctx, 1);
            return;
        }
        if (state == 2)
        {
            // waiting
            const float left = FPU_SUB_S(g.ldf(obj + 0x188), dt);
            g.stf(obj + 0x188, left);
            ctx->f[1] = 0.0f;
            ctx->f[0] = left;
            if (setCC(ctx, FPU_C_LE_S(left, 0.0f)))
                g.st32(obj + 0x180, 1);
        }
        ret(ctx, 2);
        return;
    }
    const uint32_t link = frame.at(0);
    // tell a linked object (+0xF8 or +0x100) the move is done
    auto tell = [&](uint32_t at) {
        const uint32_t other = g.ld32(obj + at);
        g.st32(link, other);
        g.st32(link + 4, obj);
        if (other != g.ld32(0x701A70u) && g.ld32(other) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {link});
    };
    const float kTurn = 360.0f;
    const float speed = g.ldf(obj + 0x184);
    const float turn = FPU_MUL_S(FPU_MUL_S(FPU_MUL_S(g.ldf(obj + 0x120), kTurn), dt), speed);
    float angle = FPU_ADD_S(g.ldf(obj + 0x134), turn);
    g.stf(obj + 0x134, angle);
    if (g.ld32(obj + 0x110) != 0)
    {
        // round and round
        if (setCC(ctx, FPU_C_LT_S(kTurn, angle)))
            g.stf(obj + 0x134, FPU_SUB_S(angle, kTurn));
        angle = g.ldf(obj + 0x134);
        if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
            g.stf(obj + 0x134, FPU_ADD_S(angle, kTurn));
    }
    else
    {
        // up to the end angle
        const float end = g.ldf(obj + 0x138);
        const bool past = setCC(ctx, FPU_C_LT_S(0.0f, speed)) ? setCC(ctx, FPU_C_LT_S(end, angle))
                                                                : setCC(ctx, FPU_C_LT_S(angle, end));
        if (past)
            g.stf(obj + 0x134, end);
        const float off = FPU_ABS_S(FPU_SUB_S(g.ldf(obj + 0x134), g.ldf(obj + 0x138)));
        if (setCC(ctx, FPU_C_LE_S(off, asFloat(0x3DCCCCCDu))))
        {
            if (g.ld32(obj + 0x10C) == 0)
            {
                // done
                if (static_cast<int16_t>(g.ld16(obj + 0xFE)) > 0)
                    tell(0xF8);
                call(rdram, ctx, runtime, 0x149330u, {obj});
            }
            else
            {
                // turn round, after a wait
                if (setCC(ctx, FPU_C_LT_S(0.0f, FPU_MUL_S(g.ldf(obj + 0x184), g.ldf(obj + 0x114)))))
                {
                    if (static_cast<int16_t>(g.ld16(obj + 0xFE)) > 0)
                        tell(0xF8);
                    g.st32(obj + 0x138, 0);
                    const float wait = g.ldf(obj + 0x11C);
                    if (setCC(ctx, FPU_C_LT_S(g.ldf(obj + 0x138), wait)))
                    {
                        g.stf(obj + 0x188, wait);
                        g.st32(obj + 0x180, 2);
                    }
                }
                else
                {
                    if (static_cast<int16_t>(g.ld16(obj + 0x106)) > 0)
                        tell(0x100);
                    const float wait = g.ldf(obj + 0x118);
                    g.st32(obj + 0x138, g.ld32(obj + 0x114));
                    if (setCC(ctx, FPU_C_LT_S(0.0f, wait)))
                    {
                        g.stf(obj + 0x188, wait);
                        g.st32(obj + 0x180, 2);
                    }
                }
                g.stf(obj + 0x184, FPU_NEG_S(g.ldf(obj + 0x184)));
            }
        }
    }
    // the start matrix turned about the pivot
    const bool moveOnly = g.ld32(obj + 0x108) != 0;
    const uint32_t m = frame.at(moveOnly ? 0x10 : 0), pos = m + 0x30;
    for (uint32_t o = 0; o < 0x40; o += 8)
        g.st64(m + o, g.ld64(obj + 0x140 + o));
    if (moveOnly)
        setReg64(ctx, 5, g.ld64(obj + 0x178)); // a1: left by the copy
    else
        setReg64(ctx, 6, g.ld64(obj + 0x160)); // a2: left by the copy
    for (uint32_t o = 0; o < 12; o += 4)
    {
        const uint32_t pivot = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + 0x124)});
        g.stf(pos + o, FPU_ADD_S(g.ldf(pos + o), FPU_NEG_S(g.ldf(pivot + o))));
    }
    ctx->f[12] = g.ldf(obj + 0x134);
    call(rdram, ctx, runtime, 0x24B8C8u, {m, obj + 0x128, 2});
    for (uint32_t o = 0; o < 12; o += 4)
    {
        const uint32_t pivot = call(rdram, ctx, runtime, 0x13C330u, {g.ld32(obj + 0x124)});
        g.stf(pos + o, FPU_ADD_S(g.ldf(pos + o), g.ldf(pivot + o)));
    }
    if (moveOnly)
    {
        const uint32_t where = call(rdram, ctx, runtime, 0x13C330u, {obj});
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(where + o, g.ld32(pos + o));
        setReg64(ctx, 6, g.ld64(pos)); // a2: left by the copy
    }
    else
    {
        const uint32_t to = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.st64(to + o, g.ld64(m + o));
        setReg64(ctx, 5, g.ld64(m + 0x20)); // a1 / a2: left by the copy
        setReg64(ctx, 6, g.ld64(m + 0x28));
    }
    call(rdram, ctx, runtime, 0x24B650u, {g.ld32(obj + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)});
    retVoid(ctx);
}
