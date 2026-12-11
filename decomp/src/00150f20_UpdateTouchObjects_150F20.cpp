// 0x150F20 UpdateTouchObjects(world, dt f12): for each of the 48 objects (0xD8 bytes from world+8): steps its timed
// motion (StepTimedMotion 0x151100) and its effect (+0xD4, Advance0C_1EF368; once that ends the effect is destroyed,
// DtorSlotOwner 3, and cleared). An active object (+0x4C) with a positive radius (+0x28) is then checked against
// every actor in the list at world+0x2894 (item at +0, next at +4): one it can touch (CanTouch_150648) gets the
// touch call of its vtable (+0xC8 this adjust, +0xCC) with the object, whose strength +0x24 is first set to +0x20
// (times dt when +0x2C is set; times world+0x2888 when +0x44 is 1); one it only overlaps (Overlaps_150580) gets
// the vtable's +0xE0 / +0xE4 call. Both, except a timed touch, add the actor to the object's list of up to 32 at
// +0x50 (count +0xD0). Leaves lo / hi from the last index mult, v0 = 0 and f0 as the game does.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

PS2X_DECOMP(0x150F20, UpdateTouchObjects, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint64_t world = reg64(ctx, 4);
    const uint32_t w = static_cast<uint32_t>(world);
    const float dt = ctx->f[12];
    const Frame frame(ctx, 0x90);
    const int saves[8][2] = {{17, 0x60}, {19, 0x40}, {16, 0x70}, {18, 0x50}, {20, 0x30}, {21, 0x20}, {22, 0x10}, {31, 0}};
    for (const auto &sv : saves)
        std::memcpy(mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), &ctx->r[sv[0]], sv[0] == 31 ? 8 : 16);
    g.stf(frame.at(0x80), ctx->f[20]);
    const auto callWith = [&](uint32_t fn, uint64_t a0, uint64_t a1) {
        setReg64(ctx, 4, a0);
        setReg64(ctx, 5, a1);
        call(rdram, ctx, runtime, fn, {});
        return static_cast<uint32_t>(reg64(ctx, 2));
    };
    // one of the actor's vtable calls: this adjusted by the half-word at +adjust, the function at +adjust + 4
    const auto actorCall = [&](uint32_t actor, uint32_t adjust, uint32_t obj) {
        const uint32_t vt = g.ld32(actor + 4u);
        const uint32_t self = actor + static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g.ld16(vt + adjust))));
        callWith(g.ld32(vt + adjust + 4u), sext(self), sext(obj));
    };

    for (uint32_t i = 0; i < 48; ++i)
    {
        const uint32_t obj = w + 8u + i * 0xD8u;
        ctx->f[12] = dt;
        callWith(0x151100u, world, sext(obj)); // StepTimedMotion
        if (g.ld32(obj + 0xD4u) != 0)
        {
            setReg64(ctx, 4, sext(g.ld32(obj + 0xD4u)));
            ctx->f[12] = dt;
            call(rdram, ctx, runtime, 0x1EF368u, {}); // Advance0C_1EF368
            if (static_cast<uint32_t>(reg64(ctx, 2)) == 0) // the effect is over
            {
                if (g.ld32(obj + 0xD4u) != 0)
                    callWith(0x1EF2D8u, sext(g.ld32(obj + 0xD4u)), 3u); // DtorSlotOwner
                g.st32(obj + 0xD4u, 0u);
            }
        }
        if (g.ld32(obj + 0x4Cu) == 0)
            continue;
        ctx->f[0] = 0.0f;
        // PS2RECOMP-QUIRK: mul.s / c.lt.s with host float rules
        if (!lt_s(0.0f, g.ldf(obj + 0x28u)))
            continue;
        for (uint32_t node = g.ld32(w + 0x2894u); node != 0; node = g.ld32(node + 4u))
        {
            const uint32_t actor = g.ld32(node);
            if (callWith(0x150648u, sext(obj), sext(actor)) != 0) // CanTouch_150648
            {
                const bool timed = g.ld32(obj + 0x2Cu) != 0;
                float strength;
                if (timed)
                {
                    ctx->f[0] = g.ldf(obj + 0x20u);
                    strength = mul_s(ctx->f[0], dt);
                }
                else
                    strength = g.ldf(obj + 0x20u);
                g.stf(obj + 0x24u, strength);
                if (g.ld32(obj + 0x44u) == 1)
                {
                    ctx->f[0] = mul_s(strength, g.ldf(w + 0x2888u));
                    g.stf(obj + 0x24u, ctx->f[0]);
                }
                actorCall(actor, 0xC8u, obj);
                if (timed)
                    continue;
            }
            else
            {
                if (callWith(0x150580u, sext(obj), sext(actor)) == 0) // Overlaps_150580
                    continue;
                actorCall(actor, 0xE0u, obj);
            }
            const uint32_t count = g.ld32(obj + 0xD0u);
            if (count < 0x20u)
            {
                g.st32(obj + 0x50u + count * 4u, actor);
                g.st32(obj + 0xD0u, count + 1u);
            }
        }
    }
    ctx->lo = sext(47u * 0xD8u);
    ctx->hi = 0;

    for (const auto &sv : saves)
        std::memcpy(&ctx->r[sv[0]], mem(rdram, frame.at(static_cast<uint32_t>(sv[1]))), sv[0] == 31 ? 8 : 16);
    ctx->f[20] = g.ldf(frame.at(0x80));
    ret(ctx, 0u);
}
