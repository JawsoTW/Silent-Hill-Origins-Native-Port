// 0x1358F0 UpdateHeadLook_1358F0(player, f12 = dt): turns the player's head toward what it looks at (only with
// +0x1878, not
// with flag bit 8 of +0xB5C, and with +0x1CC (when +0x2A4) or else +0x1C8 set). Takes the body part matrices
// (GetPartEntries135150_135150 (0x135150)) and the two bones +0x19CC, +0x19D0 (0x24B670 in the frame +0x40 +0x10).
// The rest
// angles are AimAngles_135420 (0x135420) from the second bone to its own position plus the first bone's "at"; with a
// target
// (+0x1538, else the global one at 0x338AC0 +0x104; none with flag bit 18 of +0xB5C) the wanted angles (+0x19F8 yaw,
// +0x19FC pitch) aim at its position (Call188060Ex_188460 (0x188460)), the rest yaw when behind. The pitch is held to
// +0x1A14..+0x1A10, the yaw to +0x1A1C..+0x1A18 times 1 - (pitch / its limit) squared. Looking at the same target and
// within 0.02 of both locks (+0x1A2C) the head; otherwise the head (+0x1A00, +0x1A04) moves toward the wanted angles
// at most
// +0x1A08 / +0x1A0C times dt, plus how the rest angles (+0x1A24) moved. Then the head and neck parts are turned
// (MatrixRotate24B8C8_24B8C8 (0x24B8C8) about 0x68E440 and 0x68E430) by the head angles from rest times +0x1A20 (when
// 0x3383BC) and fully (when 0x3383C0, with the two linked parts moved along, MatrixTransform24BE90_24BE90
// (0x24BE90)).PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered,
// denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x1358F0, UpdateHeadLook_1358F0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    if (g.ld32(player + 0x1878) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t flags = player + 0x320 + 0x83C;
    if ((g.ld32(flags) >> 8 & 1) != 0)
    {
        ret(ctx, 1);
        return;
    }
    const uint32_t looking = g.ld32(player + (g.ld32(player + 0x2A4) != 0 ? 0x1CCu : 0x1C8u));
    if (looking == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t head = frame.at(0), neck = frame.at(0x40), rest = frame.at(0x80), ahead = frame.at(0x90);
    const uint32_t angles = frame.at(0xA0), neck2 = frame.at(0xB0), aimAt = frame.at(0xF0), parts = frame.at(0x100);
    const uint32_t behind = frame.at(0x118);
    for (uint32_t i = 0; i < 6; ++i)
        g.st32(parts + 4 * i, 0);
    const uint32_t p = parts;
    call(rdram, ctx, runtime, 0x135150u, {player, p, p + 4, p + 8, p + 0xC, p + 0x10, p + 0x14});
    g.st32(behind, 0);
    uint32_t target = g.ld32(player + 0x1538);
    if (target == 0)
        target = g.ld32(g.ld32(0x338AC0u) + 0x104);
    call(rdram, ctx, runtime, 0x24B670u, {head, g.ld32(player + 0x19CC), g.ld32(player + 0x40) + 0x10});
    call(rdram, ctx, runtime, 0x24B670u, {neck, g.ld32(player + 0x19D0), g.ld32(player + 0x40) + 0x10});
    // the rest angles: from the neck bone along the head's "at"
    g.st32(rest + 0, 0);
    g.st32(rest + 4, 0);
    for (uint32_t o = 0; o < 12; o += 4)
        g.st32(ahead + o, g.ld32(neck + 0x30 + o));
    for (uint32_t o = 0; o < 12; o += 4)
        g.stf(ahead + o, FPU_ADD_S(g.ldf(ahead + o), g.ldf(head + 0x20 + o)));
    call(rdram, ctx, runtime, 0x135420u, {angles, neck, ahead, 0});
    g.st64(rest, g.ld64(angles));
    if ((g.ld32(flags) >> 18 & 1) != 0)
        target = 0;
    if (target != 0)
    {
        for (uint32_t o = 0; o < 0x40; o += 8)
            g.st64(neck2 + o, g.ld64(neck + o));
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(neck2 + 0x30 + o, g.ld32(head + 0x30 + o));
        setReg(ctx, 6, g.ld32(head + 0x38)); // a2 / a3: left by the copies
        setReg64(ctx, 7, g.ld64(neck + 0x30));
        call(rdram, ctx, runtime, 0x188460u, {aimAt, target});
        call(rdram, ctx, runtime, 0x135420u, {angles, neck2, aimAt, behind});
        g.st64(player + 0x19F8, g.ld64(angles));
        if (g.ld32(behind) != 0)
            g.st32(player + 0x19F8, g.ld32(rest));
    }
    else
    {
        g.st64(player + 0x19F8, g.ld64(rest));
    }
    // hold the pitch, and the yaw by how far the pitch is turned
    {
        const float pitch = g.ldf(player + 0x19FC);
        if (setCC(ctx, FPU_C_LT_S(g.ldf(player + 0x1A10), pitch)))
            g.st32(player + 0x19FC, g.ld32(player + 0x1A10));
        else if (setCC(ctx, FPU_C_LT_S(pitch, g.ldf(player + 0x1A14))))
            g.st32(player + 0x19FC, g.ld32(player + 0x1A14));
    }
    const float pitch = g.ldf(player + 0x19FC);
    const float limit = setCC(ctx, FPU_C_LT_S(0.0f, pitch)) ? g.ldf(player + 0x1A10) : g.ldf(player + 0x1A14);
    if (limit == 0.0f)
        ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
    const float r = FPU_DIV_S(pitch, limit);
    const float room = FPU_SUB_S(1.0f, FPU_MUL_S(r, r));
    const float yawMax = FPU_MUL_S(g.ldf(player + 0x1A18), room), yawMin = FPU_MUL_S(g.ldf(player + 0x1A1C), room);
    const float yaw = g.ldf(player + 0x19F8);
    if (setCC(ctx, FPU_C_LT_S(yawMax, yaw)))
        g.stf(player + 0x19F8, yawMax);
    else if (setCC(ctx, FPU_C_LT_S(yaw, yawMin)))
        g.stf(player + 0x19F8, yawMin);
    // locked on: the same target as before and already there
    const uint32_t last = g.ld32(player + 0x1A30);
    if (last == 0 || target == 0 || last != target)
        g.st32(player + 0x1A2C, 0);
    else if (g.ld32(player + 0x1A2C) == 0)
    {
        const float kNear = asFloat(0x3CA3D70Au);
        if (setCC(ctx, FPU_C_LT_S(FPU_ABS_S(FPU_SUB_S(g.ldf(player + 0x1A00), g.ldf(player + 0x19F8))), kNear)) &&
            setCC(ctx, FPU_C_LT_S(FPU_ABS_S(FPU_SUB_S(g.ldf(player + 0x1A04), g.ldf(player + 0x19FC))), kNear)))
            g.st32(player + 0x1A2C, 1);
    }
    g.st32(player + 0x1A30, target);
    if (g.ld32(behind) == 0 && g.ld32(player + 0x1A2C) != 0)
    {
        g.st64(player + 0x1A00, g.ld64(player + 0x19F8));
    }
    else
    {
        // move toward the wanted angles, at most the turn speed, plus how the rest moved
        const float restYaw = FPU_SUB_S(g.ldf(rest + 0), g.ldf(player + 0x1A24));
        const float restPitch = FPU_SUB_S(g.ldf(rest + 4), g.ldf(player + 0x1A28));
        const float yawStep = FPU_MUL_S(g.ldf(player + 0x1A08), dt);
        const float curYaw = g.ldf(player + 0x1A00);
        float dYaw = FPU_SUB_S(g.ldf(player + 0x19F8), curYaw);
        const float upYaw = FPU_ADD_S(yawStep, restYaw);
        if (setCC(ctx, FPU_C_LT_S(upYaw, dYaw)))
            dYaw = upYaw;
        else
        {
            const float downYaw = FPU_ADD_S(FPU_NEG_S(yawStep), restYaw);
            if (setCC(ctx, FPU_C_LT_S(dYaw, downYaw)))
                dYaw = downYaw;
        }
        const float pitchStep = FPU_MUL_S(g.ldf(player + 0x1A0C), dt);
        float dPitch = FPU_SUB_S(g.ldf(player + 0x19FC), g.ldf(player + 0x1A04));
        g.stf(player + 0x1A00, FPU_ADD_S(curYaw, dYaw));
        const float upPitch = FPU_ADD_S(pitchStep, restPitch);
        if (setCC(ctx, FPU_C_LT_S(upPitch, dPitch)))
            dPitch = upPitch;
        else
        {
            const float downPitch = FPU_ADD_S(FPU_NEG_S(pitchStep), restPitch);
            if (setCC(ctx, FPU_C_LT_S(dPitch, downPitch)))
                dPitch = downPitch;
        }
        g.stf(player + 0x1A04, FPU_ADD_S(g.ldf(player + 0x1A04), dPitch));
    }
    // turn the head parts by the head angles from rest
    g.st64(player + 0x1A24, g.ld64(rest));
    const float turnYaw = FPU_SUB_S(g.ldf(player + 0x1A00), g.ldf(rest + 0));
    const float turnPitch = FPU_SUB_S(g.ldf(player + 0x1A04), g.ldf(rest + 4));
    const float share = g.ldf(player + 0x1A20);
    const float shareYaw = FPU_MUL_S(turnYaw, share);
    ctx->f[0] = g.ldf(player + 0x1A00); // f0: left
    ctx->f[12] = FPU_MUL_S(turnPitch, share);
    if (g.ld32(0x3383BCu) != 0)
    {
        call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 8), 0x68E440u, 1});
        ctx->f[12] = FPU_NEG_S(shareYaw);
        call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 8), 0x68E430u, 1});
    }
    if (g.ld32(0x3383C0u) == 0)
    {
        ret(ctx, 0x340000u); // v0: left from a lui
        return;
    }
    call(rdram, ctx, runtime, 0x24B9F0u, {angles, g.ld32(parts + 0xC)});
    ctx->f[12] = turnPitch;
    call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 0xC), 0x68E440u, 1});
    ctx->f[12] = FPU_NEG_S(turnYaw);
    call(rdram, ctx, runtime, 0x24B8C8u, {g.ld32(parts + 0xC), 0x68E430u, 1});
    // the two linked parts follow
    const uint32_t linkA = g.ld32(parts + 0x10);
    if (linkA == 0 || g.ld32(parts + 0x14) == 0)
    {
        ret(ctx, g.ld32(parts + 0x14)); // v0: left
        return;
    }
    call(rdram, ctx, runtime, 0x24BE90u, {linkA, angles, 2});
    call(rdram, ctx, runtime, 0x24BE90u, {g.ld32(parts + 0x14), angles, 2});
    call(rdram, ctx, runtime, 0x24BE90u, {g.ld32(parts + 0x10), g.ld32(parts + 0xC), 2});
    call(rdram, ctx, runtime, 0x24BE90u, {g.ld32(parts + 0x14), g.ld32(parts + 0xC), 2});
    retVoid(ctx);
}
