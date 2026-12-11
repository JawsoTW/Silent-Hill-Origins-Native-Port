// 0x16D098 Update_16D098(obj): counts obj+0x9C up and, when it reaches a set limit +0xA0, releases and clears the
// ref obj+0x44 (ReleaseRef (0x1FEC30) from the holder obj+0x38, func_1FEB08 (0x1FEB08)). Then for each of the ten
// slots obj+0x4C (8 bytes: ref, ..., count half +6), skipping the slot holding +0x44's ref while the float +0xA4 is
// 0, with a positive count it logs 0x694B88 (VarArgsStub1691F0 (0x1691F0)(4, fmt, 0, ref ? ref+0x14 : 0)) and
// releases the ref when live (NotifyAndRelease (0x1FF460)). Finally, when +0xD4 is clear, +0xD8 is set and the
// name +0xD0 is not empty, RemoveByName_190758 (0x190758)(the word 0x338B2C, name) and logs 0x694BA8 with it.
#include "ps2x_decomp.h"
#include "upper_fpu.h"
// PS2RECOMP-QUIRK: float compares follow host IEEE rules (NaN, Inf, denormals), as PS2Recomp's c.cond.s does; the
// real EE FPU has no NaN/Inf/denormals, so odd inputs can compare differently (see RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16D098, Update_16D098, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t count = g.ld32(obj + 0x9C) + 1, limit = g.ld32(obj + 0xA0);
    g.st32(obj + 0x9C, count);
    if (limit != 0 && !(count < limit))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, obj + 0x44});
        call(rdram, ctx, runtime, 0x1FEB08u, {obj + 0x44});
    }
    const uint32_t box = frame.at(0);
    for (uint32_t i = 0; i < 10; ++i)
    {
        const uint32_t slot = obj + 0x4C + i * 8;
        ctx->f[0] = g.ldf(obj + 0xA4);
        if (setCC(ctx, eq_s(ctx->f[0], 0.0f)))
        {
            const uint32_t current = g.ld32(obj + 0x44);
            if (current != 0 && g.ld32(slot) == current)
                continue;
        }
        if (static_cast<int16_t>(g.ld16(slot + 6)) <= 0)
            continue;
        const uint32_t ref = g.ld32(slot);
        g.st32(box, ref);
        const uint32_t again = g.ld32(slot);
        call(rdram, ctx, runtime, 0x1691F0u, {4, 0x694B88u, 0, again != 0 ? g.ld32(again + 0x14) : 0});
        const uint32_t held = g.ld32(box);
        if (held != g.ld32(0x701A70u) && g.ld32(held) != 0)
            call(rdram, ctx, runtime, 0x1FF460u, {box});
    }
    const uint32_t busy = g.ld32(obj + 0xD4);
    if (busy != 0)
        return ret(ctx, busy);
    const uint32_t name = g.ld32(obj + 0xD0);
    if (name == 0)
        return ret(ctx, 0u);
    if (g.ld8(name) == 0)
        return ret(ctx, 0u);
    if (g.ld32(obj + 0xD8) == 0)
        return ret(ctx, 0x340000u);
    call(rdram, ctx, runtime, 0x190758u, {g.ld32(0x338B2Cu), name});
    call(rdram, ctx, runtime, 0x1691F0u, {5, 0x694BA8u, 0, g.ld32(obj + 0xD0)});
    retVoid(ctx);
}
