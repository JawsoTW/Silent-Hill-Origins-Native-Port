// 0x13CCD0 OnMessage_13CCD0(obj, msg): after the base handler CallThenOnPart4C_13BA18 (0x13BA18) the message
// id (*msg) picks: while off (+0xE8 clear) +0xD8 starts the effect (Start_13CBF0 (0x13CBF0)), as 0x6BF880 always
// does;
// while on, +0xE0 or 0x6BF888 stop it: the light +0xF4 leaves the world list at 0x338BC4 (Remove_199028 (0x199028)),
// SetAttachedChild_2D7278 (0x2D7278)(+0xF0, 0), ReleaseAndFree_2D6E18 (0x2D6E18)), the atomic +0xF0 and its frame are
// destroyed (RpAtomicSetFrame_255FC0 (0x255FC0), RwFrameDestroy_226348 (0x226348), RpAtomicDestroy_2554D0
// (0x2554D0)),
// the update id 0x6F8880 is dropped from the set +0x38 (ReleaseRef_1FEC30 (0x1FEC30)) and +0xE8 = 0. The update id
// copies the light's matrix (+0xF4 +0x10 +8) into the frame +0x40, its rows scaled by +0x160 / +0x164 / +0x168 when
// +0x17C
// is set (ClearFlags20003_24B650 (0x24B650), LinkIntoList731084_2264B8 (0x2264B8)).
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13CCD0, OnMessage_13CCD0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x40);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    auto stop = [&]() {
        const uint32_t light = g.ld32(obj + 0xF4);
        if (light != 0)
        {
            call(rdram, ctx, runtime, 0x199028u, {g.ld32(0x338BC4u), light});
            if (g.ld32(obj + 0xF0) != 0)
                call(rdram, ctx, runtime, 0x2D7278u, {g.ld32(obj + 0xF0), 0});
            call(rdram, ctx, runtime, 0x2D6E18u, {g.ld32(obj + 0xF4)});
            g.st32(obj + 0xF4, 0);
        }
        const uint32_t atomic = g.ld32(obj + 0xF0);
        if (atomic != 0)
        {
            const uint32_t atomicFrame = g.ld32(atomic + 4);
            call(rdram, ctx, runtime, 0x255FC0u, {atomic, 0});
            call(rdram, ctx, runtime, 0x226348u, {atomicFrame});
            call(rdram, ctx, runtime, 0x2554D0u, {g.ld32(obj + 0xF0)});
            g.st32(obj + 0xF0, 0);
        }
        const uint32_t v0 = call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
        g.st32(obj + 0xE8, 0);
        return v0;
    };
    if (g.ld32(obj + 0xE8) == 0)
    {
        if (id == g.ld32(obj + 0xD8))
        {
            (static_cast<void>(call(rdram, ctx, runtime, 0x13CBF0u, {obj})), retVoid(ctx));
            return;
        }
    }
    else if (id == g.ld32(obj + 0xE0))
    {
        ret(ctx, stop());
        return;
    }
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t light = g.ld32(obj + 0xF4);
        if (light == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t from = g.ld32(g.ld32(light + 0x10) + 8), m = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(m + i, g.ld32(from + i));
        if (g.ld32(obj + 0x17C) != 0)
        {
            for (uint32_t row = 0; row < 3; ++row)
                for (uint32_t i = 0; i < 0xC; i += 4)
                    g.stf(m + 0x10 * row + i, FPU_MUL_S(g.ldf(m + 0x10 * row + i), g.ldf(obj + 0x160 + 4 * row)));
        }
        // a1 .. t0: left by the 64-bit copy
        setReg(ctx, 5, g.ld32(obj + 0x40));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(from + 0x28 + 4)) << 32 | g.ld32(from + 0x28));
        setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x30 + 4)) << 32 | g.ld32(from + 0x30));
        setReg64(ctx, 8, static_cast<uint64_t>(g.ld32(from + 0x38 + 4)) << 32 | g.ld32(from + 0x38));
        call(rdram, ctx, runtime, 0x24B650u, {m});
        (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(0x6BF880u))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x13CBF0u, {obj})), retVoid(ctx));
        return;
    }
    if (id != g.ld32(0x6BF888u))
    {
        ret(ctx, 0x6C0000u); // the lui of the id's address, left in v0
        return;
    }
    if (g.ld32(obj + 0xE8) == 0)
    {
        ret(ctx, 0);
        return;
    }
    ret(ctx, stop());
}
