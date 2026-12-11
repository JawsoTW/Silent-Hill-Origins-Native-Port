// 0x137F08 StrikeTarget_137F08(self): one blow of a character's weapon at its target +0x1538. The weapon state (the
// manager *0x338B2C's +0x6C) loses a use unless its +0x60 is 999999, the method +0xA8 fills a record (with
// func_138DB0 / func_138E88 and self) that starts or gets the list of the slot +0x1A84[params +0xC8], and the part
// named 0x63 of +0x16CC is framed by +0x1AB0 (coloured with params +0xD4 where func_25E8F8 says 0). With a target
// in front of it (its normalised direction within 0.98 of the facing func_13C3D0 gives) and no wall in between
// (QuerySegmentBsp_218558 from 1.6 above the feet to the target's point func_188060), the blow lands unless,
// past the reach params +0xB4 (scaled by +0xBC / +0xC0 for the linked object's +0x88), a roll of 0..99 is over
// 100 - (distance - reach) * params +0xB8; state 8 (IsState8_137940) always lands. A landing blow may push the
// target away (StartJump_127030 with params +0xCC, +0xD0) as its methods +0x180, +0x90, +0x70 and params +0xE4
// say, then the damage (the method +0xA0 less params +0xC4 per unit of distance, not below 0, times the
// target's +0x2D64) goes to the target's method +0xB8 with the hit record (flags 0x440, or 0x450 with params
// +0xE4) and the direction to it; its method +0x104 hears where it came from, and unless its method +0x50 then
// says so, func_157820 shows the hit. FindAndUse_1903E8 ends it with the params.PS2RECOMP-QUIRK: the compares follow
// IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x137F08, StrikeTarget_137F08, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t self = arg(ctx, 0);
    const Frame frame(ctx, 0x170);
    const uint32_t record = frame.at(0), colour = frame.at(0x20), linkSlot = frame.at(0xA0);
    const uint32_t a = frame.at(0x20), b = frame.at(0x30), c = frame.at(0x40), d = frame.at(0x50);
    const uint32_t e = frame.at(0x60), h = frame.at(0x70), from = frame.at(0x80), way = frame.at(0x90);
    auto copy3 = [&](uint32_t to, uint32_t src) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.st32(to + o, g.ld32(src + o));
    };
    auto sub3 = [&](uint32_t to, uint32_t x, uint32_t y) {
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(to + o, FPU_SUB_S(g.ldf(x + o), g.ldf(y + o)));
    };
    // to unit length (Dot3_1190B0, then sqrt); a zero length is kept as the scale
    auto normalize = [&](uint32_t v) {
        call(rdram, ctx, runtime, 0x1190B0u, {v, v});
        const float length = FPU_SQRT_S(ctx->f[0]);
        const float scale = setCC(ctx, FPU_C_LT_S(0.0f, length)) ? FPU_DIV_S(1.0f, length) : length;
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(v + o, FPU_MUL_S(g.ldf(v + o), scale));
    };
    // a method (offset, address) at vtable + slot, called on base + offset: the method in v0, the vtable in v1
    auto method = [&](uint32_t vtable, uint32_t slot, uint32_t base) {
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + slot));
        const uint32_t fn = g.ld32(vtable + slot + 4);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        return call(rdram, ctx, runtime, fn, {base + delta});
    };

    const uint32_t manager = g.ld32(0x338B2Cu);
    const uint32_t weapon = g.ld32(manager + 0x6C);
    const uint32_t target = g.ld32(self + 0x1538);
    const uint32_t params = call(rdram, ctx, runtime, 0x1902E0u, {manager, weapon});
    if (g.ld32(weapon + 0x60) != 999999u) // 999999: no limit
        g.st32(weapon + 0x64, g.ld32(weapon + 0x64) - 1);

    g.st32(linkSlot, self + 4);
    {
        const uint32_t vtable = g.ld32(self + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0xA8));
        const uint32_t fn = g.ld32(vtable + 0xAC);
        setReg(ctx, 2, vtable);
        setReg(ctx, 3, fn);
        call(rdram, ctx, runtime, fn, {self + delta, record});
    }
    g.st32(record, 0x138DB0u);
    g.st32(record + 4, 0x138E88u);
    g.st32(record + 0x1C, self);
    const uint32_t lists = g.ld32(0x338668u);
    const uint32_t slot = g.ld32(self + 0x1A84 + (g.ld32(params + 0xC8) << 2));
    const uint32_t node = call(rdram, ctx, runtime, 0x165AB8u, {lists, slot, g.ld32(self + 0xC), record, 0, 0});
    if (g.ld32(node + 0x20) != 0)
    {
        call(rdram, ctx, runtime, 0x165718u, {lists, g.ld32(node), 0});
        call(rdram, ctx, runtime, 0x165AF8u, {lists, g.ld32(node)});
    }

    // the part named 0x63 framed by +0x1AB0
    const uint32_t parts = g.ld32(self + 0x16CC);
    const uint32_t index = call(rdram, ctx, runtime, 0x1376D8u, {parts, 0x63});
    if (index != 0xFFFFFFFFu)
    {
        const uint32_t entry = (index << 4) + g.ld32(parts + 0x10);
        call(rdram, ctx, runtime, 0x22B5A8u, {g.ld32(self + 0x1AB0), g.ld32(entry + 0xC)});
        if (call(rdram, ctx, runtime, 0x25E8F8u, {g.ld32(self + 0x1AB0)}) == 0)
        {
            g.stu64(colour, g.ldu64(params + 0xD4));
            g.stu64(colour + 8, g.ldu64(params + 0xDC));
            call(rdram, ctx, runtime, 0x257128u, {g.ld32(self + 0x1AB0), colour});
            const uint32_t frameObj = g.ld32(self + 0x1AB0);
            call(rdram, ctx, runtime, 0x17BAA8u, {g.ld32(0x33870Cu), frameObj, g.ld32(g.ld32(linkSlot) + 8)});
        }
    }

    auto strike = [&]() {
        float distance = 0.0f;
        if (target == 0)
            return;
        const uint32_t aim = target + 0x40, reaction = target + 0x84;
        const uint32_t me = a, there = b, toward = c, facing = d;

        // is the target in front?
        call(rdram, ctx, runtime, 0x13C308u, {self, me});
        call(rdram, ctx, runtime, 0x13C308u, {aim, there});
        sub3(e, there, me);
        copy3(d, e);
        copy3(toward, d);
        setReg64(ctx, 7, g.ldu64(d));
        normalize(toward);
        call(rdram, ctx, runtime, 0x13C3D0u, {self, facing});
        const float x = FPU_MUL_S(g.ldf(facing), g.ldf(toward)), y = FPU_MUL_S(g.ldf(facing + 4), g.ldf(toward + 4));
        const float ahead = FPU_ADD_S(FPU_ADD_S(x, y), FPU_MUL_S(g.ldf(facing + 8), g.ldf(toward + 8)));
        if (!setCC(ctx, FPU_C_LT_S(asFloat(0x3F7AE148u), ahead))) // 0.98
            return;

        // and nothing in the way?
        const uint32_t world = call(rdram, ctx, runtime, 0x178E58u, {g.ld32(g.ld32(0x33870Cu) + 0xC)});
        call(rdram, ctx, runtime, 0x188060u, {target, a});
        call(rdram, ctx, runtime, 0x13C308u, {self, b});
        g.stf(b + 4, FPU_ADD_S(g.ldf(b + 4), asFloat(0x3FCCCCCDu))); // 1.6 up
        if (call(rdram, ctx, runtime, 0x218558u, {world, b, a, 0}) != 0)
            return;

        // within reach, or lucky
        bool lands = true;
        if (call(rdram, ctx, runtime, 0x137940u, {self}) == 0)
        {
            call(rdram, ctx, runtime, 0x13C308u, {self, c});
            sub3(h, a, c);
            copy3(e, h);
            copy3(d, e);
            setReg64(ctx, 5, g.ldu64(e));
            setReg(ctx, 6, g.ld32(e + 8));
            setReg(ctx, 7, g.ld32(h + 8));
            float scale = 1.0f;
            if (g.ld32(g.ld32(g.ld32(linkSlot) + 8) + 0x88) != 0)
            {
                const bool other = g.ld32(self + 0x1988) != 0 && g.ld32(self + 0x198C) == 0;
                scale = other ? g.ldf(params + 0xBC) : g.ldf(params + 0xC0);
            }
            const float reach = FPU_MUL_S(g.ldf(params + 0xB4), scale);
            const float xx = FPU_MUL_S(g.ldf(d), g.ldf(d)), yy = FPU_MUL_S(g.ldf(d + 4), g.ldf(d + 4));
            const float square = FPU_ADD_S(FPU_ADD_S(xx, yy), FPU_MUL_S(g.ldf(d + 8), g.ldf(d + 8)));
            distance = FPU_SQRT_S(square);
            if (setCC(ctx, FPU_C_LT_S(FPU_MUL_S(reach, reach), square)))
            {
                const float chance = FPU_SUB_S(100.0f, FPU_MUL_S(FPU_SUB_S(distance, reach), g.ldf(params + 0xB8)));
                if (setCC(ctx, FPU_C_LE_S(chance, 0.0f)))
                    lands = false;
                else
                {
                    const uint32_t roll = call(rdram, ctx, runtime, 0x281910u, {}) % 100u;
                    if (setCC(ctx, FPU_C_LT_S(chance, FPU_CVT_S_W(roll))))
                        lands = false;
                }
            }
        }
        if (!lands)
            return;

        // the hit record
        const uint32_t hit = c;
        g.st32(hit, 0);
        g.st32(hit + 4, g.ld32(params + 0xE4) != 0 ? 0x450u : 0x440u);

        // pushed away?
        const uint32_t ready = method(g.ld32(target + 0x74), 0x180, aim);
        bool busy = method(g.ld32(target + 0x88), 0x90, reaction) != 0;
        if (!busy)
            busy = method(g.ld32(target + 0x88), 0x70, reaction) != 0;
        const bool push = ready != 0 && (busy ? g.ld32(params + 0xE4) != 0 : g.ld32(params + 0xE4) == 0);
        if (push)
        {
            const uint32_t away = d;
            call(rdram, ctx, runtime, 0x13C308u, {aim, away});
            for (uint32_t o = 0; o < 12; o += 4)
            {
                const uint32_t mine = call(rdram, ctx, runtime, 0x13C330u, {self});
                g.stf(away + o, FPU_SUB_S(g.ldf(away + o), g.ldf(mine + o)));
            }
            normalize(away);
            ctx->f[12] = g.ldf(params + 0xCC);
            ctx->f[13] = g.ldf(params + 0xD0);
            call(rdram, ctx, runtime, 0x127030u, {aim, away});
        }

        // the damage
        const uint32_t body = self + 0x44;
        setReg(ctx, 5, body);
        method(g.ld32(self + 0x48), 0xA0, body);
        float damage = FPU_SUB_S(ctx->f[0], FPU_MUL_S(g.ldf(params + 0xC4), distance));
        if (setCC(ctx, FPU_C_LT_S(damage, 0.0f)))
            damage = 0.0f;
        damage = FPU_MUL_S(damage, g.ldf(target + 0x2D64));
        if (method(g.ld32(self + 0x48), 0x80, body) != 0)
            return;
        const uint32_t point = h, dir = e;
        call(rdram, ctx, runtime, 0x188060u, {target, point});
        call(rdram, ctx, runtime, 0x13C308u, {self, dir});
        sub3(dir, point, dir);
        normalize(dir);
        copy3(d, point);
        g.st32(target + 0x2D80, 3);
        setReg(ctx, 5, body);
        setReg(ctx, 6, hit);
        setReg(ctx, 7, dir);
        setReg(ctx, 8, 0);
        ctx->f[12] = damage;
        method(g.ld32(target + 0x88), 0xB8, reaction);

        // where it came from, then the hit shown
        const uint32_t vtable = g.ld32(target + 0x88);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x100));
        const uint32_t state = method(vtable, 0x50, reaction);
        const uint32_t heard = g.ld32(vtable + 0x104);
        setReg(ctx, 8, heard);
        call(rdram, ctx, runtime, heard, {reaction + delta, d, dir, state});
        if (method(g.ld32(target + 0x88), 0x50, reaction) != 0)
            return;
        copy3(from, d);
        copy3(way, dir);
        setReg64(ctx, 6, g.ldu64(d));
        setReg(ctx, 7, g.ld32(d + 8));
        setReg64(ctx, 4, g.ldu64(dir));
        setReg(ctx, 5, g.ld32(dir + 8));
        const uint32_t effects = call(rdram, ctx, runtime, 0x1586D8u, {});
        call(rdram, ctx, runtime, 0x157820u, {effects, static_cast<uint32_t>(cvtWS(damage)), from, way});
    };
    strike();
    call(rdram, ctx, runtime, 0x1903E8u, {g.ld32(0x338B2Cu), params});
    retVoid(ctx);
}
