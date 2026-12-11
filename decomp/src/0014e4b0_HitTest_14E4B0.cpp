// 0x14E4B0 HitTest_14E4B0(shot, f12 = dt): while a shot is still flying (+0x18 below 0.01) it is tested for what it
// hits. Its
// sphere is the centre +0x7C with radius +0x94 + +0x130 * dt. A shot of the enemies (+0xA4 not 0) is tested
// against the player (*0x6F8948's +0x14, when func_1A4760 says so) and the list func_1A47B0 gives: each target's
// sphere (methods +0xD8 / +0xE0 of the vtable +0x34) must touch it (SpheresTouch_197250) and meet it as it moves
// by +0x120 * dt (MovingSpheresMeet_196F48); a hit sets +0xE8 (unless +0x108) and, for a hittable kind (1, 2, 4
// at the target's +0x44) whose method +0x38 agrees, gives the method +0xC0 the shot, a hit record (flag 0x10
// unless its methods +0x70 or +0x68 say no) and the damage +0x98; it stops at the first hit. A player's shot
// is tested against the target *0x6F8948's +0x14: its sphere (radius 1, 1 up from GetPart40Vec40_13C308), then
// each capsule (GetCapsule_105388 over the groups its method +0x28 lists) within +0x94 of the shot's centre;
// a hit sets +0xE8 and is given as above. A shot that hit with +0xEC above 0 and +0xDC set then turns to face
// along +0x88 - +0x7C (Vec3Normalize_24EA20, SetLookBasis_14DEE8).PS2RECOMP-QUIRK: the compares follow IEEE rules as
// PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14E4B0, HitTest_14E4B0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t shot = arg(ctx, 0);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x1B0);
    const uint32_t sphere = frame.at(0), other = frame.at(0x30), list = frame.at(0x60), items = frame.at(0x68);
    const uint32_t mover = frame.at(0x90), still = frame.at(0xC0);
    // 12 bytes as the game copies them: a doubleword into register lo, the last word into register hi
    auto copy3 = [&](uint32_t to, uint32_t src, int lo, int hi) {
        const uint64_t first = g.ldu64(src);
        const uint32_t last = g.ld32(src + 8);
        setReg64(ctx, lo, first);
        setReg(ctx, hi, last);
        g.stu64(to, first);
        g.st32(to + 8, last);
    };
    auto length3 = [&](float x, float y, float z) {
        return FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
    };
    auto method = [&](uint32_t vtable, uint32_t slot, uint32_t base, bool methodInV0) {
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4);
        setReg(ctx, methodInV0 ? 3 : 2, vtable);
        setReg(ctx, methodInV0 ? 2 : 3, fn);
        return call(rdram, ctx, runtime, fn, {base + delta});
    };
    // the kinds that take hits (the jump tables 0x691ED0 / 0x691EF0)
    auto hittable = [&](uint32_t kind) { return kind == 1 || kind == 2 || kind == 4; };
    // the hit given to a target: its method +0xC0 (shot, record, f12 = damage), if its method +0x38 agrees
    auto giveHit = [&](uint32_t target, uint32_t vtableAt, uint32_t record) {
        if (method(g.ld32(vtableAt), 0x38, target, true) == 0)
            return;
        bool full = true;
        if (method(g.ld32(vtableAt), 0x70, target, true) != 0)
            full = false;
        else if (method(g.ld32(vtableAt), 0x68, target, true) != 0)
            full = false;
        g.st32(record, 0);
        g.st32(record + 4, 0x10);
        g.st32(record + 4, full ? g.ld32(record + 4) | 0x10 : g.ld32(record + 4) & ~0x10u);
        setReg(ctx, 5, shot);
        setReg(ctx, 6, record);
        ctx->f[12] = g.ldf(shot + 0x98);
        method(g.ld32(vtableAt), 0xC0, target, false);
    };

    ctx->f[0] = g.ldf(shot + 0x18);
    if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], asFloat(0x3C23D70Au)))) // 0.01: landed
    {
        retVoid(ctx);
        return;
    }
    const float radius = FPU_ADD_S(g.ldf(shot + 0x94), FPU_MUL_S(g.ldf(shot + 0x130), dt));
    copy3(sphere, shot + 0x7C, 3, 4);
    g.stf(sphere + 0x20, radius);

    if (g.ld32(shot + 0xA4) != 0)
    {
        // an enemies' shot: the player and the list of targets, up to the first hit
        call(rdram, ctx, runtime, 0x3124F4u, {list, 0, 0x2C});
        if (call(rdram, ctx, runtime, 0x1A4760u, {}) != 0)
        {
            const uint32_t from = call(rdram, ctx, runtime, 0x1A47B0u, {});
            g.st32(list + 4, g.ld32(from + 8));
            for (uint32_t i = 0; i < g.ld32(list + 4); ++i)
                g.st32(items + 4 * i, g.ld32(from + 0xC + 4 * i));
            uint32_t holder = call(rdram, ctx, runtime, 0x1D8030u, {});
            if ((holder != 0 ? g.ld32(holder + 0x14) : 0) != 0)
            {
                holder = call(rdram, ctx, runtime, 0x1D8030u, {});
                const uint32_t player = holder != 0 ? g.ld32(holder + 0x14) : 0;
                const uint32_t n = g.ld32(list + 4);
                g.st32(items + 4 * n, player);
                g.st32(list + 4, n + 1);
            }
        }
        if (g.ld32(list) != g.ld32(list + 4) && g.ld32(shot + 0xE8) == 0)
        {
            do
            {
                auto item = [&] { return g.ld32(items + 4 * g.ld32(list)); };
                uint32_t target = item();
                setReg(ctx, 5, other);
                setReg(ctx, 6, target);
                method(g.ld32(target + 0x34), 0xD8, target, false);
                target = item();
                setReg(ctx, 5, target);
                method(g.ld32(target + 0x34), 0xE0, target, true);
                g.stf(other + 0x20, ctx->f[0]);
                if (call(rdram, ctx, runtime, 0x197250u, {sphere, other}) != 0)
                {
                    copy3(mover, shot + 0x7C, 2, 3);
                    g.stf(mover + 0x20, g.ldf(shot + 0x94));
                    copy3(mover + 0x10, shot + 0x120, 6, 2);
                    for (uint32_t o = 0; o < 12; o += 4)
                        g.stf(mover + 0x10 + o, FPU_MUL_S(g.ldf(mover + 0x10 + o), dt));
                    target = item();
                    {
                        const uint32_t vtable = g.ld32(target + 0x34);
                        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xD8));
                        const uint32_t fn = g.ld32(vtable + 0xDC);
                        setReg(ctx, 3, vtable);
                        setReg(ctx, 6, fn);
                        setReg(ctx, 7, target);
                        call(rdram, ctx, runtime, fn, {target + delta, still});
                    }
                    target = item();
                    setReg(ctx, 5, target);
                    method(g.ld32(target + 0x34), 0xE0, target, true);
                    g.stf(still + 0x20, ctx->f[0]);
                    g.st32(still + 0x18, 0);
                    g.st32(still + 0x14, 0);
                    g.st32(still + 0x10, 0);
                    if (call(rdram, ctx, runtime, 0x196F48u, {still, mover}) != 0)
                    {
                        if (g.ld32(shot + 0x108) == 0)
                            g.st32(shot + 0xE8, 1);
                        target = item();
                        const uint32_t body = target != 0 ? target + 0x44 : 0;
                        if (hittable(g.ld32(body)))
                            giveHit(body, body + 4, frame.at(0xF0));
                    }
                }
                if (g.ld32(list) < g.ld32(list + 4))
                    g.st32(list, g.ld32(list) + 1);
            } while (g.ld32(list) != g.ld32(list + 4) && g.ld32(shot + 0xE8) == 0);
        }
    }
    else
    {
        // a player's shot: the target's sphere, then its capsules
        const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u, {}) + 0x14);
        call(rdram, ctx, runtime, 0x13C308u, {target, other});
        g.stf(other + 0x20, 1.0f);
        g.stf(other + 4, FPU_ADD_S(g.ldf(other + 4), 1.0f));
        if (call(rdram, ctx, runtime, 0x197250u, {other, sphere}) != 0)
        {
            const uint32_t body = target + 0x44;
            setReg(ctx, 5, body);
            const uint32_t capsules = method(g.ld32(target + 0x48), 0x28, body, true);
            if (capsules != 0)
            {
                bool hit = false;
                const int32_t groups = static_cast<int32_t>(g.ld32(capsules + 4));
                for (int32_t group = 0; group < groups && !hit; ++group)
                {
                    int32_t count = 0;
                    if (group >= 0 && static_cast<uint32_t>(group) < g.ld32(capsules + 4))
                        count = static_cast<int32_t>(g.ld32(g.ld32(capsules + 8) + 12 * group));
                    for (int32_t k = 0; k < count && !hit; ++k)
                    {
                        // the capsule: ends +0x60 and +0x70, radius +0x80
                        const uint32_t cap = list, axis = mover, near = still, gap = frame.at(0xD0);
                        const uint32_t centre = frame.at(0xA0), rel = frame.at(0xB0);
                        if (call(rdram, ctx, runtime, 0x105388u, {capsules, static_cast<uint32_t>(group),
                                                                  static_cast<uint32_t>(k), cap}) == 0)
                            continue;
                        const float reach = FPU_ADD_S(g.ldf(cap + 0x20), g.ldf(shot + 0x94));
                        copy3(axis, cap + 0x10, 5, 6);
                        for (uint32_t o = 0; o < 12; o += 4)
                            g.stf(axis + o, FPU_SUB_S(g.ldf(axis + o), g.ldf(cap + o)));
                        const float ax = g.ldf(axis), ay = g.ldf(axis + 4), az = g.ldf(axis + 8);
                        const float length = length3(ax, ay, az);
                        const float inverse = FPU_DIV_S(1.0f, length);
                        g.stf(axis, FPU_MUL_S(ax, inverse));
                        g.stf(axis + 8, FPU_MUL_S(az, inverse));
                        g.stf(axis + 4, FPU_MUL_S(ay, inverse));
                        copy3(centre, shot + 0x7C, 4, 5);
                        copy3(rel, centre, 3, 4);
                        for (uint32_t o = 0; o < 12; o += 4)
                            g.stf(rel + o, FPU_SUB_S(g.ldf(rel + o), g.ldf(cap + o)));
                        const float x = FPU_MUL_S(g.ldf(axis), g.ldf(rel));
                        const float y = FPU_MUL_S(g.ldf(axis + 4), g.ldf(rel + 4));
                        const float along = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(axis + 8), g.ldf(rel + 8)));
                        uint32_t off; // the shot's centre from the nearest point of the capsule's axis
                        if (!setCC(ctx, FPU_C_LT_S(0.0f, along)))
                            off = rel; // before the first end
                        else if (setCC(ctx, FPU_C_LT_S(length, along)))
                        {
                            copy3(near, centre, 2, 3); // past the second end
                            for (uint32_t o = 0; o < 12; o += 4)
                                g.stf(near + o, FPU_SUB_S(g.ldf(near + o), g.ldf(cap + 0x10 + o)));
                            off = near;
                        }
                        else
                        {
                            g.stf(axis + 8, FPU_MUL_S(g.ldf(axis + 8), along));
                            g.stf(axis, FPU_MUL_S(g.ldf(axis), along));
                            g.stf(axis + 4, FPU_MUL_S(g.ldf(axis + 4), along));
                            copy3(near, cap, 6, 2);
                            for (uint32_t o = 0; o < 12; o += 4)
                                g.stf(near + o, FPU_ADD_S(g.ldf(near + o), g.ldf(axis + o)));
                            copy3(gap, centre, 5, 6);
                            for (uint32_t o = 0; o < 12; o += 4)
                                g.stf(gap + o, FPU_SUB_S(g.ldf(gap + o), g.ldf(near + o)));
                            off = gap;
                        }
                        const float ox = g.ldf(off), oy = g.ldf(off + 4), oz = g.ldf(off + 8);
                        const float distance = length3(ox, oy, oz);
                        ctx->f[0] = distance;
                        if (setCC(ctx, FPU_C_LE_S(distance, reach)))
                            hit = true;
                    }
                }
                if (hit)
                {
                    g.st32(shot + 0xE8, 1);
                    if (hittable(g.ld32(target + 0x44)))
                        giveHit(body, target + 0x48, mover);
                }
            }
        }
    }

    // a shot that hit turns to face along its path (v0 and f0 as the game leaves them on the way out)
    setReg(ctx, 2, g.ld32(shot + 0xE8));
    if (reg(ctx, 2) == 0)
    {
        retVoid(ctx);
        return;
    }
    ctx->f[0] = 0.0f;
    if (!setCC(ctx, FPU_C_LT_S(0.0f, g.ldf(shot + 0xEC))))
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 2, g.ld32(shot + 0xDC));
    if (reg(ctx, 2) != 0)
    {
        const uint32_t dir = list;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(dir + o, FPU_SUB_S(g.ldf(shot + 0x88 + o), g.ldf(shot + 0x7C + o)));
        call(rdram, ctx, runtime, 0x24EA20u, {dir, dir});
        call(rdram, ctx, runtime, 0x14DEE8u, {shot, dir});
    }
    retVoid(ctx);
}
