// 0x122AE0 ThrowItem_122AE0(player, id, item): throws the carried item: the thrown thing (item +8) starts at the hand
// (GetField24_165870 (0x165870), GetField4IfField0_165850 (0x165850) on the inventory 0x338668, its +4 +0x40), with
// the speed from the body's (+0x44) method 0xA0 (+0x5C), the body (+0x6C), the world (+0x70), 1 (+0x84) and +0xF34
// (+0x8C).
// With an aim point (+0xF30, the point +0xF40) it flies straight at it (Vec3Normalize_24EA20 (0x24EA20)). Otherwise
// it
// flies at the one in view (Addr6F8948_1D8030 (0x1D8030) +0x14, GetPart40_13C330 (0x13C330)), aimed at its height
// when that
// is up to 1.8 above, else 1 above; when that flat direction is more than about 45 degrees off the player's facing
// (GetPart30_13C3C0 (0x13C3C0), Dot3_1190B0 (0x1190B0) dot below 0.7) it flies along the facing turned 45 degrees
// toward
// it instead (GetPart10_13C350 (0x13C350) picks the side, MatrixRotate24B8C8 (0x24B8C8) about 0x68C4F8). +0x40 gets
// the
// flat length of the aim (sqrtf _26D4B8 (0x26D4B8) when sqrt.s gives NaN). The aim is cleared, the hand's link
// (0x6BEFB8, not when it is 0x701A70) released when set (NotifyAndRelease_1FF460 (0x1FF460) on {it, thing}), and the
// item taken out of the inventory (Remove_164248 (0x164248), RemoveId21C_103880 (0x103880)).PS2RECOMP-QUIRK: the
// compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x122AE0, ThrowItem_122AE0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t player = arg(ctx, 0), id = arg(ctx, 1), item = arg(ctx, 2);
    const Frame frame(ctx, 0x100);
    auto copy3 = [&](uint32_t to, uint32_t from) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(from + o));
    };
    const uint32_t body = player + 0x44;
    call(rdram, ctx, runtime, 0x165870u, {g.ld32(0x338668u), id, item});
    const uint32_t hand = call(rdram, ctx, runtime, 0x165850u, {g.ld32(0x338668u), id});
    const uint32_t thing = g.ld32(item + 8), pos = thing + 0x10, aim = thing + 0x20;
    copy3(pos, g.ld32(hand + 4) + 0x40);
    const uint32_t vtable = g.ld32(body + 0x4);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA0));
    const uint32_t method = g.ld32(vtable + 0xA4);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {body + delta});
    g.stf(thing + 0x5C, ctx->f[0]);
    g.st32(thing + 0x6C, body);
    g.st32(thing + 0x70, g.ld32(player + 0xC));
    g.st32(thing + 0x84, 1);
    g.st32(thing + 0x8C, g.ld32(player + 0xF34));
    const uint32_t dir = frame.at(0), target = frame.at(0x10), tmp = frame.at(0x20), flat = frame.at(0x30);
    setReg(ctx, 7, 1); // a3: left
    call(rdram, ctx, runtime, 0x3124F4u, {dir, 0, 0xC});
    if (g.ld32(player + 0xF30) != 0)
    {
        // straight at the aim point
        const uint32_t point = player + 0xF40;
        g.stf(tmp + 0, FPU_SUB_S(g.ldf(point + 0), g.ldf(pos + 0)));
        g.stf(tmp + 4, FPU_SUB_S(g.ldf(point + 4), g.ldf(pos + 4)));
        g.stf(tmp + 8, FPU_SUB_S(g.ldf(point + 8), g.ldf(pos + 8)));
        copy3(target, tmp);
        copy3(dir, target);
        setReg64(ctx, 6, g.ld64(target)); // a2 / a3: left by the copy
        setReg(ctx, 7, g.ld32(target + 8));
        call(rdram, ctx, runtime, 0x24EA20u, {aim, dir});
    }
    else
    {
        // at the one in view, at its height when up to 1.8 above, else 1 above
        const uint32_t view = call(rdram, ctx, runtime, 0x1D8030u);
        copy3(target, call(rdram, ctx, runtime, 0x13C330u, {g.ld32(view + 0x14)}));
        const float from = g.ldf(pos + 4), to = g.ldf(target + 4);
        if (FPU_C_LT_S(to, from) && FPU_C_LT_S(from, FPU_ADD_S(to, asFloat(0x3FE66666u))))
            g.stf(target + 4, from);
        else
            g.stf(target + 4, FPU_ADD_S(g.ldf(target + 4), 1.0f));
        g.stf(flat + 0, FPU_SUB_S(g.ldf(target + 0), g.ldf(pos + 0)));
        g.stf(flat + 4, FPU_SUB_S(g.ldf(target + 4), g.ldf(pos + 4)));
        g.stf(flat + 8, FPU_SUB_S(g.ldf(target + 8), g.ldf(pos + 8)));
        copy3(tmp, flat);
        copy3(dir, tmp);
        copy3(aim, dir);
        setReg(ctx, 6, g.ld32(dir + 8)); // a2 / a3: left by the copies
        setReg(ctx, 7, g.ld32(tmp + 8));
        call(rdram, ctx, runtime, 0x24EA20u, {aim, aim});
        // how far that is off the facing, flat
        const uint32_t facing = tmp;
        copy3(facing, call(rdram, ctx, runtime, 0x13C3C0u, {player}));
        copy3(flat, aim);
        setReg64(ctx, 7, g.ld64(aim)); // a3: left by the copy
        g.st32(flat + 4, 0);
        call(rdram, ctx, runtime, 0x1190B0u, {flat, flat});
        const float len = FPU_SQRT_S(ctx->f[0]);
        float k = len;
        if (setCC(ctx, FPU_C_LT_S(0.0f, len)))
            k = FPU_DIV_S(1.0f, len);
        const float fx = FPU_MUL_S(g.ldf(flat + 0), k);
        const float fy = FPU_MUL_S(g.ldf(flat + 4), k);
        const float fz = FPU_MUL_S(g.ldf(flat + 8), k);
        g.stf(flat + 0, fx);
        g.stf(flat + 4, fy);
        g.stf(flat + 8, fz);
        const float xy = FPU_ADD_S(FPU_MUL_S(fx, g.ldf(facing + 0)), FPU_MUL_S(fy, g.ldf(facing + 4)));
        const float along = FPU_ADD_S(xy, FPU_MUL_S(fz, g.ldf(facing + 8)));
        if (setCC(ctx, FPU_C_LT_S(along, asFloat(0x3F333333u))))
        {
            // more than about 45 degrees off: the facing turned 45 degrees toward it
            const uint32_t side = frame.at(0x40), m = frame.at(0x50);
            copy3(side, call(rdram, ctx, runtime, 0x13C350u, {player}));
            const float sxy = FPU_ADD_S(FPU_MUL_S(fx, g.ldf(side + 0)), FPU_MUL_S(fy, g.ldf(side + 4)));
            const float toSide = FPU_ADD_S(sxy, FPU_MUL_S(fz, g.ldf(side + 8)));
            g.stf(m + 0x00, 1.0f);
            g.stf(m + 0x28, 1.0f);
            g.st32(m + 0x0C, g.ld32(m + 0x0C) | 0x20003u);
            g.stf(m + 0x14, 1.0f);
            for (uint32_t o : {0x10u, 0x08u, 0x04u, 0x24u, 0x20u, 0x18u, 0x38u, 0x34u, 0x30u})
                g.stf(m + o, 0.0f);
            ctx->f[12] = setCC(ctx, FPU_C_LT_S(0.0f, toSide)) ? 45.0f : -45.0f;
            call(rdram, ctx, runtime, 0x24B8C8u, {m, 0x68C4F8u, 0});
            for (uint32_t c = 0; c < 12; c += 4)
            {
                const float a = FPU_MUL_S(g.ldf(facing + 0), g.ldf(m + 0x00 + c));
                const float b = FPU_MUL_S(g.ldf(facing + 4), g.ldf(m + 0x10 + c));
                const float d = FPU_MUL_S(g.ldf(facing + 8), g.ldf(m + 0x20 + c));
                g.stf(aim + c, FPU_ADD_S(FPU_ADD_S(a, b), d));
            }
        }
    }
    // the flat length of the aim
    const float x = g.ldf(dir + 0), z = g.ldf(dir + 8);
    ctx->f[12] = FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(z, z));
    float speed = FPU_SQRT_S(ctx->f[12]);
    if (!setCC(ctx, FPU_C_EQ_S(speed, speed)))
    {
        call(rdram, ctx, runtime, 0x26D4B8u);
        speed = ctx->f[0];
    }
    g.stf(thing + 0x40, speed);
    g.stf(player + 0xF40, 0.0f);
    g.st32(player + 0xF30, 0);
    g.stf(player + 0xF48, 0.0f);
    g.stf(player + 0xF44, 0.0f);
    // let go of the hand's link
    const uint32_t link = frame.at(0x10);
    g.st32(link + 4, thing);
    const uint32_t held = g.ld32(0x6BEFB8u);
    g.st32(link, held);
    if (held != g.ld32(0x701A70u) && g.ld32(held) != 0)
        call(rdram, ctx, runtime, 0x1FF460u, {link});
    call(rdram, ctx, runtime, 0x164248u, {g.ld32(0x338668u), id});
    call(rdram, ctx, runtime, 0x103880u, {player, id});
    retVoid(ctx);
}
