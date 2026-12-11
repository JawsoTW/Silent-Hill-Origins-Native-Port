// 0x129B70 UpdateTurnOnSpot_129B70(self, f12 = dt): the turning-on-the-spot states of a character (+0x2BF8), turning
// its
// wanted facing +0x2C00 (from its facing GetPart30_13C3C0, the stick direction GetFlatDirection_1299E8 and its right
// GetPart10_13C350). The angle between two directions is acos of their clamped dot product, negative where the
// second is to the left. In mode 3 (+0x28A4, unless +0x2840 is set with +0x28A0 = 2) it turns toward +0x2890 at
// +0x278C per second (state 1), or snaps to it within 5 degrees. Otherwise: state 0, with the stick held (+0x2AA8's
// +0x78 = 0) over 15 degrees away, starts a turn: 2 / 3 (right / left) under 90 degrees, else a quick turn 4 / 5
// keeping the start facing +0x2C10 and stick +0x2C20; states 2 / 3 turn at +0x278C per second while +0x2BF0, to 6
// within 5 degrees or past 90; 4 / 5 turn by the angle +0x2BFC times the animation's progress (+0xB7C / +0xB84),
// to 6 (facing +0x2C20) when done; 1 and 6 go back to 0 (clearing +0x2BFC, +0x2C10, +0x2C20) once +0x2BF0 is 0.
// +0x2BF4 keeps +0x2BF0; the entries named +0x2994 / +0x299C of +0x360 get -1 / 1 / 0 for states 4 / 5 and 2 / 3
// (SetEntryValueByName_1A00B8).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never
// ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x129B70, UpdateTurnOnSpot_129B70, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0xF0);
    const uint32_t facing = frame.at(0), stick = frame.at(0x10), right = frame.at(0x20);
    const uint32_t from = frame.at(0x30), to = frame.at(0x40), side = frame.at(0x50);
    const uint32_t entries = self + 0x360;
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t dst, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(dst, first);
        g.st32(dst + 8, last);
    };
    auto dot3 = [&](uint32_t a, uint32_t b) {
        const float x = FPU_MUL_S(g.ldf(a), g.ldf(b)), y = FPU_MUL_S(g.ldf(a + 4), g.ldf(b + 4));
        return FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(a + 8), g.ldf(b + 8)));
    };
    // the angle from `from` to `to` (acos of the dot clamped to -1..1 through the slots -1, dot, 1 at `slots`),
    // negative where `to` is on the far side of `side`
    auto angleBetween = [&](uint32_t slots) {
        const float d = dot3(from, to);
        g.stf(slots, -1.0f);
        g.stf(slots + 4, d);
        g.stf(slots + 8, 1.0f);
        const uint32_t low = setCC(ctx, FPU_C_LT_S(-1.0f, d)) ? slots + 4 : slots;
        const uint32_t pick = setCC(ctx, FPU_C_LT_S(g.ldf(low), 1.0f)) ? low : slots + 8;
        ctx->f[12] = g.ldf(pick);
        call(rdram, ctx, runtime, 0x26CC80u, {});
        float angle = ctx->f[0];
        if (setCC(ctx, FPU_C_LT_S(dot3(to, side), 0.0f)))
            angle = FPU_NEG_S(angle);
        return angle;
    };
    // `to` turned by `angle` about the vertical into side (y = 0), then into from and +0x2C00
    auto turn = [&](float angle, int lo1, int hi1, int lo2, int hi2) {
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C3A0u, {});
        const float c = ctx->f[0];
        ctx->f[12] = angle;
        call(rdram, ctx, runtime, 0x26C590u, {});
        const float s = ctx->f[0];
        const float x = g.ldf(to), z = g.ldf(to + 8);
        g.stf(side + 4, 0.0f);
        g.stf(side + 8, FPU_SUB_S(FPU_MUL_S(z, c), FPU_MUL_S(x, s)));
        g.stf(side, FPU_ADD_S(FPU_MUL_S(x, c), FPU_MUL_S(z, s)));
        copy3(from, side, lo1, hi1);
        copy3(self + 0x2C00, from, lo2, hi2);
    };
    auto setState = [&](uint32_t state) { g.st32(self + 0x2BF8, state); };
    const float kSnap = asFloat(0x3DB2B8C2u), kQuarter = asFloat(0x3FC90FDBu); // 5 degrees, pi / 2

    copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {self + 0x40}), 3, 6);
    call(rdram, ctx, runtime, 0x1299E8u, {stick, self});
    copy3(right, call(rdram, ctx, runtime, 0x13C350u, {self + 0x40}), 3, 5);
    copy3(self + 0x2C00, facing, 8, 2);

    if (g.ld32(self + 0x28A4) == 3)
    {
        const bool held = g.ld32(self + 0x2840) != 0 && g.ld32(self + 0x28A0) == 2;
        if (!held)
        {
            // mode 3: turn toward +0x2890
            copy3(from, facing, 6, 7);
            setState(1);
            copy3(to, self + 0x2890, 4, 5);
            copy3(side, right, 8, 4);
            const float angle = angleBetween(frame.at(0x60));
            const float size = FPU_ABS_S(angle);
            g.stf(self + 0x2BFC, angle);
            g.stf(frame.at(0x70), size);
            if (setCC(ctx, FPU_C_LT_S(size, kSnap)))
            {
                copy3(from, self + 0x2890, 7, 8);
                copy3(self + 0x2C00, from, 4, 5);
                g.stf(self + 0x2BFC, 0.0f);
            }
            else
            {
                const uint32_t stepAt = frame.at(0x6C);
                g.stf(stepAt, FPU_MUL_S(g.ldf(self + 0x278C), dt));
                float step = setCC(ctx, FPU_C_LT_S(size, g.ldf(stepAt))) ? g.ldf(frame.at(0x70)) : g.ldf(stepAt);
                g.stf(stepAt, step);
                if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
                {
                    step = FPU_NEG_S(step);
                    g.stf(stepAt, step);
                }
                copy3(to, facing, 8, 2);
                turn(g.ldf(stepAt), 5, 6, 2, 3);
            }
        }
    }
    else
    {
        switch (g.ld32(self + 0x2BF8)) // the jump table at 0x68C9E0
        {
        case 0: // still: start a turn toward the stick
            if (setCC(ctx, FPU_C_EQ_S(g.ldf(g.ld32(self + 0x2AA8) + 0x78), 0.0f)))
            {
                copy3(from, facing, 6, 7);
                copy3(to, stick, 3, 4);
                copy3(side, right, 7, 8);
                const float angle = angleBetween(frame.at(0x74));
                const float size = FPU_ABS_S(angle);
                g.stf(self + 0x2BFC, angle);
                if (setCC(ctx, FPU_C_LT_S(asFloat(0x3E860A92u), size))) // 15 degrees
                {
                    if (setCC(ctx, FPU_C_LT_S(size, kQuarter)))
                        setState(setCC(ctx, FPU_C_LT_S(0.0f, angle)) ? 2 : 3);
                    else
                    {
                        // a quick turn: from this facing, toward this stick
                        copy3(self + 0x2C10, facing, 6, 7);
                        copy3(self + 0x2C20, stick, 3, 4);
                        setState(setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(self + 0x2BFC))) ? 4 : 5);
                    }
                }
            }
            break;
        case 2:
        case 3: // turning toward the stick
            if (g.ld32(self + 0x2BF0) != 0)
            {
                copy3(from, facing, 7, 8);
                copy3(to, stick, 4, 5);
                copy3(side, right, 8, 4);
                const float angle = angleBetween(frame.at(0x80));
                const float size = FPU_ABS_S(angle);
                g.stf(self + 0x2BFC, angle);
                g.stf(frame.at(0x90), size);
                if (setCC(ctx, FPU_C_LT_S(size, kSnap)))
                {
                    copy3(self + 0x2C00, stick, 7, 8);
                    setState(6);
                }
                else if (setCC(ctx, FPU_C_LT_S(kQuarter, size)))
                    setState(6);
                else
                {
                    const uint32_t stepAt = frame.at(0x8C);
                    g.stf(stepAt, FPU_MUL_S(g.ldf(self + 0x278C), dt));
                    float step = setCC(ctx, FPU_C_LT_S(size, g.ldf(stepAt))) ? g.ldf(frame.at(0x90)) : g.ldf(stepAt);
                    if (setCC(ctx, FPU_C_LT_S(angle, 0.0f)))
                        step = FPU_NEG_S(step);
                    copy3(to, facing, 5, 6);
                    turn(step, 3, 4, 7, 8);
                    setState(setCC(ctx, FPU_C_LT_S(0.0f, step)) ? 2 : 3);
                }
            }
            break;
        case 4:
        case 5: // a quick turn, as far as the animation has gone
            if (g.ld32(self + 0x2BF0) != 0)
            {
                const float progress = FPU_DIV_S(g.ldf(entries + 0x81C), g.ldf(entries + 0x824));
                copy3(to, self + 0x2C10, 5, 6);
                turn(FPU_MUL_S(g.ldf(self + 0x2BFC), progress), 2, 3, 6, 7);
                if (setCC(ctx, FPU_C_LE_S(1.0f, progress)))
                {
                    setState(6);
                    copy3(self + 0x2C00, self + 0x2C20, 3, 4);
                }
            }
            break;
        case 1:
        case 6: // done: back to still once +0x2BF0 is 0
            if (g.ld32(self + 0x2BF0) == 0)
            {
                setState(0);
                for (uint32_t o : {0x2C14u, 0x2C18u, 0x2C10u, 0x2C24u, 0x2C28u, 0x2C20u, 0x2BFCu})
                    g.st32(self + o, 0);
            }
            break;
        default:
            break;
        }
    }

    // the turn animations' weights
    g.st32(self + 0x2BF4, g.ld32(self + 0x2BF0));
    uint32_t state = g.ld32(self + 0x2BF8);
    ctx->f[12] = state == 4 ? -1.0f : state == 5 ? 1.0f : 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {entries, self + 0x2994});
    state = g.ld32(self + 0x2BF8);
    ctx->f[12] = state == 2 ? -1.0f : state == 3 ? 1.0f : 0.0f;
    call(rdram, ctx, runtime, 0x1A00B8u, {entries, self + 0x299C});
    retVoid(ctx);
}
