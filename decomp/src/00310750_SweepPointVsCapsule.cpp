// 0x310750 SweepPointVsCapsule (obj, from, to, hit): moves a point from `from` toward `to` against obj's volume (half height +0x40,
// radius +0x44, +0x4C the extra radius of the rounded ends) for at most 4 steps. It classifies the point against the
// cylinder (bit 0: between the end planes, bit 1: inside the radius), then tests the side (0x2AA350 / 0x2AA550) and the
// end caps (0x2AA858), keeping the nearest hit as a fraction num / den at sp+0x60. On a hit, hit +0 = obj, +0x1C the
// summed fraction, +4 the point and +0x10 the surface normal (some normalised through 0x2AA760); returns 1, or 0 when
// nothing is hit. Float code is kept at register level (exact order and the f12-f13 the callees see)
#include "decomp_d.h"
#include "upper_fpu.h" // the float helpers of the second decomp thread (0310)
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x310750, SweepPointVsCapsule, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), from = arg(ctx, 1), to = arg(ctx, 2), hit = arg(ctx, 3);
    float *const f = ctx->f;
    float saved[9]; // f20-f28 are callee-saved
    for (int k = 0; k < 9; ++k)
        saved[k] = f[20 + k];
    const Frame frame(ctx, 0x180);
    // the frame: +0 pos, +0x10 to, +0x20 delta, +0x30 normal, +0x40 a copy of 0x6B1080, +0x50 scratch (+0x58 cap z),
    // +0x60 the best hit (num, den), +0x70 / +0x80 / +0x90 / +0xA0 the candidates
    const uint32_t sp = frame.at(0), pos = sp, end = sp + 0x10, delta = sp + 0x20, normal = sp + 0x30;
    const uint32_t axis = sp + 0x40, scratch = sp + 0x50, best = sp + 0x60;
    auto copy12 = [&](uint32_t dst, uint32_t src) { g.st64(dst, g.ld64(src)); g.st32(dst + 8, g.ld32(src + 8)); };
    auto copy8 = [&](uint32_t dst, uint32_t src) { g.st64(dst, g.ld64(src)); };
    uint32_t state = 0;  // s1: bit 0 between the end planes, bit 1 inside the radius
    int32_t found = 0;   // s0: the best hit's result (> 0: there is one)
    int32_t r = 0;       // a callee's v0
    uint32_t steps = 4;  // s6
    uint32_t capOk = 0;  // v1 of the side test
    copy12(axis, 0x6B1080u);
    jal(rdram, ctx, runtime, 0x3124F4u, {scratch, 0, 0xC}); // memset(scratch, 0, 12)
    f[23] = g.ldf(obj + 0x44);
    f[25] = g.ldf(obj + 0x4C);
    f[24] = g.ldf(obj + 0x40);
    copy12(pos, from);
    f[26] = add_s(f[23], f[25]);
    copy12(end, to);
    f[0] = g.ldf(end + 0);
    f[2] = g.ldf(pos + 0);
    f[1] = g.ldf(end + 4);
    f[0] = sub_s(f[0], f[2]);
    f[3] = g.ldf(pos + 4);
    f[4] = g.ldf(end + 8);
    f[2] = g.ldf(pos + 8);
    f[1] = sub_s(f[1], f[3]);
    g.stf(delta + 0, f[0]);
    f[4] = sub_s(f[4], f[2]);
    g.stf(delta + 4, f[1]);
    f[0] = 0.0f;
    g.stf(delta + 8, f[4]);
    // f28: the sign of delta z (0 when it is 0, -1 when it is not >= 0)
    f[28] = f[0];
    if (!le_s(f[0], f[4]))
        f[28] = -1.0f;
    else if (lt_s(f[0], f[4]))
        f[28] = 1.0f;
    f[0] = neg_s(f[24]);
    // f22: which end plane the point is beyond (-1 / +1), or 0 between them (state bit 0)
    f[1] = g.ldf(pos + 8);
    if (le_s(f[1], f[0]))
    {
        f[22] = -1.0f;
        f[0] = g.ldf(pos + 0);
    }
    else
    {
        f[0] = g.ldf(pos + 0);
        if (le_s(f[24], f[1]))
            f[22] = 1.0f;
        else
        {
            f[22] = 0.0f;
            state = 1;
        }
    }
    f[2] = mul_s(f[23], f[23]);
    f[1] = g.ldf(pos + 4);
    f[0] = mul_s(f[0], f[0]);
    f[1] = mul_s(f[1], f[1]);
    f[20] = add_s(f[0], f[1]); // the squared distance from the axis
    if (lt_s(f[20], f[2]))
        state |= 2;
    g.st32(hit + 0x1C, 0);
    g.st32(hit + 0, obj);
    f[21] = g.ldf(hit + 0x1C);
    f[27] = 1.0f;

    step:
    f[0] = mul_s(f[22], f[24]);
    g.stf(scratch + 8, f[0]);
    if (state & 2)
        goto insideRadius;
    if (state != 0)
    {
        f[0] = mul_s(f[26], f[26]);
        goto beside;
    }
    // outside the radius and beyond an end plane: the rounded rim (0x2AA550) and the side
    if (lt_s(f[21], f[25]))
    {
        f[12] = f[23];
        f[13] = f[25];
        found = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA550u, {best, pos, delta, scratch, axis}));
    }
    else
        found = 0;
    if (found > 0)
    {
        f[0] = g.ldf(best);
        if (eq_s(f[0], f[21])) // touching already: the normal from the axis out to the point
        {
            f[0] = rsqrt_s(f[27], f[20]);
            f[0] = mul_s(f[23], f[0]);
            f[3] = g.ldf(pos + 4);
            f[2] = g.ldf(pos + 0);
            f[4] = mul_s(f[3], f[0]);
            f[0] = mul_s(f[2], f[0]);
            g.stf(scratch + 4, f[4]);
            g.stf(scratch + 0, f[0]);
            f[2] = sub_s(f[2], f[0]);
            f[1] = g.ldf(pos + 8);
            f[3] = sub_s(f[3], f[4]);
            f[0] = g.ldf(scratch + 8);
            g.stf(normal + 0, f[2]);
            f[1] = sub_s(f[1], f[0]);
            g.stf(normal + 4, f[3]);
            g.stf(normal + 8, f[1]);
            f[12] = 0.0f;
            jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis});
            goto hitDone;
        }
    }
    f[12] = f[23];
    r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {sp + 0x70, pos, delta, scratch, axis, 0, 1}));
    if (r > 0)
    {
        f[1] = g.ldf(best);
        bool take = found <= 0;
        if (!take)
        {
            f[3] = g.ldf(sp + 0x74);
            f[0] = g.ldf(sp + 0x70);
            f[2] = g.ldf(best + 4);
            f[1] = mul_s(f[1], f[3]);
            f[0] = mul_s(f[0], f[2]);
            take = le_s(f[0], f[1]); // nearer: 0x70/0x74 <= best (cross-multiplied)
        }
        if (take)
        {
            copy8(best, sp + 0x70);
            found = r;
            state = 2;
        }
    }
    f[0] = mul_s(f[28], f[22]);
    if (lt_s(f[0], f[21])) // moving toward the end plane it is beyond: the cap
    {
        f[12] = f[22];
        f[13] = f[24];
        r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA858u, {sp + 0x80, pos, delta, 2}));
        if (r > 0)
        {
            f[1] = g.ldf(best);
            bool take = found <= 0;
            if (!take)
            {
                f[3] = g.ldf(sp + 0x84);
                f[0] = g.ldf(sp + 0x80);
                f[2] = g.ldf(best + 4);
                f[1] = mul_s(f[1], f[3]);
                f[0] = mul_s(f[0], f[2]);
                take = le_s(f[0], f[1]);
            }
            if (take)
            {
                f[22] = 0.0f;
                found = r;
                copy8(best, sp + 0x80);
                state = 1;
            }
        }
    }
    if (found <= 0)
    {
        ret(ctx, 0);
        goto out;
    }
    f[2] = g.ldf(best);
    if (state != 0)
        goto advance;
    // hit the rounded rim: move there, the normal from the rim circle out to the point, over the rim radius
    f[1] = g.ldf(best + 4);
    f[0] = g.ldf(hit + 0x1C);
    f[6] = div_s(f[2], f[1]);
    f[0] = add_s(f[0], f[6]);
    g.stf(hit + 0x1C, f[0]);
    f[1] = g.ldf(delta + 0);
    f[5] = g.ldf(delta + 4);
    f[1] = mul_s(f[1], f[6]);
    f[0] = g.ldf(delta + 8);
    f[5] = mul_s(f[5], f[6]);
    f[3] = g.ldf(pos + 0);
    f[0] = mul_s(f[0], f[6]);
    f[2] = g.ldf(pos + 4);
    f[4] = g.ldf(pos + 8);
    f[3] = add_s(f[3], f[1]);
    f[2] = add_s(f[2], f[5]);
    f[4] = add_s(f[4], f[0]);
    g.stf(pos + 0, f[3]);
    g.stf(pos + 4, f[2]);
    g.stf(pos + 8, f[4]);
    f[0] = mul_s(f[3], f[3]);
    f[1] = mul_s(f[2], f[2]);
    f[0] = add_s(f[0], f[1]);
    f[0] = rsqrt_s(f[27], f[0]);
    f[0] = mul_s(f[23], f[0]);
    f[5] = mul_s(f[2], f[0]);
    f[0] = mul_s(f[3], f[0]);
    g.stf(scratch + 4, f[5]);
    g.stf(scratch + 0, f[0]);
    f[3] = sub_s(f[3], f[0]);
    f[1] = g.ldf(scratch + 8);
    f[2] = sub_s(f[2], f[5]);
    f[4] = sub_s(f[4], f[1]);
    f[0] = div_s(f[27], f[25]);
    f[4] = mul_s(f[4], f[0]);
    f[3] = mul_s(f[3], f[0]);
    f[2] = mul_s(f[2], f[0]);
    g.stf(normal + 8, f[4]);
    g.stf(normal + 0, f[3]);
    g.stf(normal + 4, f[2]);
    goto hitDone;

    beside: // between the end planes, outside the radius (f0 = (radius + rim)^2)
    if (le_s(f[20], f[0]))
    {
        // within the rim radius already: the normal is the point flattened onto z = 0, normalised
        copy12(normal, pos);
        g.st32(normal + 8, 0);
        f[12] = g.ldf(normal + 8);
        jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis});
        goto hitDone;
    }
    f[12] = f[26];
    r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {best, pos, delta, scratch, axis, 0, 0}));
    // PS2RECOMP-QUIRK: bltz tests only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
    if (r < 0)
        goto miss;
    f[7] = g.ldf(pos + 8);
    capOk = 1;
    f[4] = g.ldf(delta + 8);
    f[0] = mul_s(f[28], f[7]);
    f[3] = mul_s(f[28], f[4]);
    f[1] = sub_s(f[24], f[0]);
    g.stf(sp + 0x94, f[3]);
    if (!le_s(f[1], f[3]))
        capOk = 0;
    g.stf(sp + 0x90, f[1]); // the distance to the end plane it moves toward, over its z speed
    f[5] = g.ldf(best);
    if (r > 0)
    {
        f[2] = g.ldf(best + 4);
        bool side = true;
        if (static_cast<int32_t>(capOk) > 0)
        {
            f[1] = mul_s(f[1], f[2]);
            f[0] = mul_s(f[5], f[3]);
            side = le_s(f[0], f[1]); // the side is reached before the end plane
        }
        if (side) // hit the side: move there, the normal is the point flattened, over the radius + rim
        {
            f[6] = div_s(f[5], f[2]);
            f[0] = g.ldf(hit + 0x1C);
            f[0] = add_s(f[0], f[6]);
            g.stf(hit + 0x1C, f[0]);
            f[2] = g.ldf(delta + 0);
            f[3] = g.ldf(delta + 4);
            f[4] = mul_s(f[4], f[6]);
            f[2] = mul_s(f[2], f[6]);
            f[1] = g.ldf(pos + 0);
            f[3] = mul_s(f[3], f[6]);
            f[0] = g.ldf(pos + 4);
            f[4] = add_s(f[7], f[4]);
            f[1] = add_s(f[1], f[2]);
            f[0] = add_s(f[0], f[3]);
            g.stf(pos + 8, f[4]);
            g.stf(pos + 0, f[1]);
            g.stf(pos + 4, f[0]);
            copy12(normal, pos);
            f[2] = div_s(f[27], f[26]);
            f[0] = g.ldf(normal + 0);
            f[1] = g.ldf(normal + 4);
            f[0] = mul_s(f[0], f[2]);
            g.stf(normal + 8, f[21]);
            f[1] = mul_s(f[1], f[2]);
            g.stf(normal + 0, f[0]);
            g.stf(normal + 4, f[1]);
            goto hitDone;
        }
    }
    f[22] = f[28];
    if (static_cast<int32_t>(capOk) <= 0)
        goto miss;
    copy8(best, sp + 0x90); // it leaves through the end plane first: step there and go on
    state = 0;
    goto advanceBest;

    insideRadius:
    f[1] = g.ldf(pos + 8);
    if (state != 2)
        goto inside;
    // inside the radius, beyond an end plane: the cap (0x2AA858), then the side from inside
    f[13] = add_s(f[24], f[25]);
    f[12] = f[22];
    found = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA858u, {best, pos, delta, 2}));
    // PS2RECOMP-QUIRK: bltz tests only the low 32 bits of v0 in PS2Recomp (all 64 on the PS2); same for a sign-extended v0
    if (found < 0)
        goto miss;
    f[0] = g.ldf(best);
    if (found > 0 && eq_s(f[0], f[21])) // on the cap already: the normal is its axis direction
    {
        g.stf(normal + 8, f[22]);
        goto flatNormal;
    }
    f[12] = f[23];
    r = static_cast<int32_t>(jal(rdram, ctx, runtime, 0x2AA350u, {sp + 0xA0, pos, delta, scratch, axis, 1, 1}));
    if (r > 0)
    {
        f[1] = g.ldf(best);
        bool take = found <= 0;
        if (!take)
        {
            f[3] = g.ldf(sp + 0xA4);
            f[0] = g.ldf(sp + 0xA0);
            f[2] = g.ldf(best + 4);
            f[1] = mul_s(f[1], f[3]);
            f[0] = mul_s(f[0], f[2]);
            take = le_s(f[0], f[1]);
        }
        if (take)
        {
            copy8(best, sp + 0xA0);
            state = 0;
        }
    }
    f[2] = g.ldf(best);
    if (state == 0)
        goto advanceBest;
    // hit the cap: move there, the normal is (0, 0, f22)
    f[0] = g.ldf(best + 4);
    f[1] = g.ldf(hit + 0x1C);
    f[6] = div_s(f[2], f[0]);
    g.stf(normal + 0, f[21]);
    g.stf(normal + 8, f[22]);
    g.stf(normal + 4, f[21]);
    f[1] = add_s(f[1], f[6]);
    g.stf(hit + 0x1C, f[1]);
    f[4] = g.ldf(delta + 0);
    f[5] = g.ldf(delta + 4);
    f[4] = mul_s(f[4], f[6]);
    f[3] = g.ldf(delta + 8);
    f[5] = mul_s(f[5], f[6]);
    f[2] = g.ldf(pos + 0);
    f[3] = mul_s(f[3], f[6]);
    f[0] = g.ldf(pos + 4);
    f[1] = g.ldf(pos + 8);
    f[2] = add_s(f[2], f[4]);
    f[0] = add_s(f[0], f[5]);
    f[1] = add_s(f[1], f[3]);
    g.stf(pos + 0, f[2]);
    g.stf(pos + 4, f[0]);
    g.stf(pos + 8, f[1]);
    goto hitDone;

    inside: // inside the volume: pick the normal by which is nearer, the side or an end
    f[0] = mul_s(f[1], f[1]);
    if (lt_s(f[20], f[0]))
    {
        g.stf(normal + 8, f[21]);
        g.stf(normal + 4, f[21]);
        g.stf(normal + 0, f[21]);
        if (lt_s(f[1], f[21]))
        {
            f[0] = -1.0f;
            g.stf(normal + 8, f[0]);
        }
        else
            g.stf(normal + 8, f[27]);
        goto hitDone;
    }
    copy12(normal, pos);
    f[12] = f[21];
    g.st32(normal + 8, 0);
    jal(rdram, ctx, runtime, 0x2AA760u, {normal, normal, axis});
    goto hitDone;

    flatNormal:
    g.st32(normal + 4, 0);
    g.st32(normal + 0, 0);
    goto hitDone;

    advanceBest:
    f[2] = g.ldf(best);
    advance: // step to the best hit (f2 = its num) and go round again from there
    f[1] = g.ldf(best + 4);
    f[0] = g.ldf(hit + 0x1C);
    f[6] = div_s(f[2], f[1]);
    f[0] = add_s(f[0], f[6]);
    g.stf(hit + 0x1C, f[0]);
    f[1] = g.ldf(delta + 0);
    f[2] = g.ldf(delta + 4);
    f[1] = mul_s(f[1], f[6]);
    f[0] = g.ldf(delta + 8);
    f[2] = mul_s(f[2], f[6]);
    f[4] = g.ldf(pos + 0);
    f[0] = mul_s(f[0], f[6]);
    f[3] = g.ldf(pos + 4);
    f[5] = g.ldf(pos + 8);
    f[4] = add_s(f[4], f[1]);
    f[3] = add_s(f[3], f[2]);
    f[5] = add_s(f[5], f[0]);
    g.stf(pos + 0, f[4]);
    g.stf(pos + 4, f[3]);
    g.stf(pos + 8, f[5]);
    f[1] = g.ldf(end + 0);
    f[2] = g.ldf(end + 4);
    f[1] = sub_s(f[1], f[4]);
    f[0] = g.ldf(end + 8);
    f[2] = sub_s(f[2], f[3]);
    f[0] = sub_s(f[0], f[5]);
    g.stf(delta + 0, f[1]);
    g.stf(delta + 4, f[2]);
    g.stf(delta + 8, f[0]);
    f[4] = mul_s(f[4], f[4]);
    f[3] = mul_s(f[3], f[3]);
    --steps;
    f[20] = add_s(f[4], f[3]);
    if (steps != 0)
        goto step;
    miss:
    ret(ctx, 0);
    goto out;

    hitDone:
    copy12(hit + 4, pos);
    copy12(hit + 0x10, normal);
    ret(ctx, 1);
    out:
    for (int k = 0; k < 9; ++k)
        f[20 + k] = saved[k];
}
