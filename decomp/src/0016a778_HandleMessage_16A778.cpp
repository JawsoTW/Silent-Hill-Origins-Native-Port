// 0x16A778 HandleMessage_16A778(obj, msg): msg = {id, data}. The id +0x44 (re)starts the effect: unregisters +0x38
// (ReleaseRef 0x1FEC30), makes one (New18_1EECF8 0x1EF340) into +0x54, attaches it to GetPart40 (0x13C330)(obj)
// (Call226760Field4 0x1EF3A0), sets its +0x10 to obj+0x4C (SetFloat10_1EF3C0 0x1EF3C0) and +0x14 to 1 / obj+0x50
// (SetFloat14_1EF3C8 0x1EF3C8) and registers for 0x6F8880 (Call1FECD8IfNot701A70 0x1FF260). The id at 0x6F8880 advances
// it by data->+8 (Advance0C_1EF368 0x1EF368); when that returns 0 it is deleted (DtorSlotOwner (0x1EF2D8) with 3) and
// unregistered.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x16A778, HandleMessage_16A778, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    const uint32_t id = g.ld32(msg);
    setReg(ctx, 6, msg);
    setReg(ctx, 5, obj + 0x44);
    if (id == g.ld32(obj + 0x44))
    {
        call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38});
        const uint32_t effect = call(rdram, ctx, runtime, 0x1EF340u);
        g.st32(obj + 0x54, effect);
        if (effect == 0)
            return retVoid(ctx);
        const uint32_t part = call(rdram, ctx, runtime, 0x13C330u, {obj});
        call(rdram, ctx, runtime, 0x1EF3A0u, {g.ld32(obj + 0x54), part});
        ctx->f[12] = g.ldf(obj + 0x4C);
        call(rdram, ctx, runtime, 0x1EF3C0u, {g.ld32(obj + 0x54)});
        ctx->f[0] = 1.0f;
        ctx->f[12] = div_s(1.0f, g.ldf(obj + 0x50));
        call(rdram, ctx, runtime, 0x1EF3C8u, {g.ld32(obj + 0x54)});
        call(rdram, ctx, runtime, 0x1FF260u, {obj + 0x38, 0x6F8880u, 0, 0x8000u});
        return retVoid(ctx);
    }
    setReg(ctx, 3, 0x700000u);
    const uint32_t step = g.ld32(0x6F8880u);
    if (id != step)
        return ret(ctx, step);
    const uint32_t data = g.ld32(msg + 4);
    ctx->f[12] = g.ldf(data + 8);
    const uint32_t effect = g.ld32(obj + 0x54);
    if (effect == 0)
        return ret(ctx, data);
    setReg(ctx, 2, data);
    setReg(ctx, 4, effect);
    if (call(rdram, ctx, runtime, 0x1EF368u) != 0)
        return retVoid(ctx);
    if (const uint32_t again = g.ld32(obj + 0x54); again != 0)
        call(rdram, ctx, runtime, 0x1EF2D8u, {again, 3});
    g.st32(obj + 0x54, 0);
    call(rdram, ctx, runtime, 0x1FEC30u, {obj + 0x38, 0x6F8880u});
    retVoid(ctx);
}
