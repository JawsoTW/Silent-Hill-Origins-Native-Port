// 0x14B1E8 CheckNearby_14B1E8(obj): when the name +0x48 is empty or the value found for it (func_1F48D0
// (0x1F48D0)(), func_1F4F58 (0x1F4F58)(.., *0x3384E4, 0), func_1F4D20 (0x1F4D20)(.., name, &value)) equals +0x4C: the
// player's target (func_1D8030 (0x1D8030)()->+0x14) with the reach r = (+0xC)->+0x100 + 2: while not engaged (+0x64
// and
// *0x3384EC clear, func_1A47B0 (0x1A47B0)()->+8 below 3) a target within (r + 6)^2 but beyond r^2 (func_126F20
// (0x126F20) from func_13C308 (0x13C308)(obj)) engages (func_14B7A0 (0x14B7A0), +0x64 = *0x3384EC = 1); once engaged,
// a
// target beyond (r + 6)^2 of +0x68 (func_13C330 (0x13C330)) disengages (func_14B760 (0x14B760), +0x64 = 0). Returns
// what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14B1E8, CheckNearby_14B1E8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x80);
    const uint32_t at = frame.at(0), value = frame.at(0x10);
    const uint32_t name = g.ld32(obj + 0x48);
    if (name != 0 && static_cast<int8_t>(g.ld8(name)) != 0)
    {
        g.st32(value, 0);
        const uint32_t table = g.ld32(0x3384E4u);
        uint32_t found = call(rdram, ctx, runtime, 0x1F48D0u);
        if (found != 0)
            found = call(rdram, ctx, runtime, 0x1F4F58u, {found, table, 0});
        if (found != 0)
            found = call(rdram, ctx, runtime, 0x1F4D20u, {found, name, value}) != 0 ? 1 : 0;
        if (found == 0)
        {
            ret(ctx, g.ld32(value));
            return;
        }
        const uint32_t diff = g.ld32(value) ^ g.ld32(obj + 0x4C);
        if (diff != 0)
        {
            setReg(ctx, 3, 0);
            ret(ctx, diff);
            return;
        }
    }
    const float reach = g.ldf(g.ld32(obj + 0xC) + 0x100);
    const uint32_t target = g.ld32(call(rdram, ctx, runtime, 0x1D8030u) + 0x14);
    const uint32_t engaged = g.ld32(obj + 0x64);
    if (engaged == 0)
    {
        if (g.ld32(0x3384ECu) != 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t state = call(rdram, ctx, runtime, 0x1A47B0u);
        if (g.ld32(state + 8) >= 3)
        {
            ret(ctx, 0);
            return;
        }
        if (target == 0)
        {
            setReg(ctx, 5, at); // a1: set in the branch's delay slot
            ret(ctx, state);
            return;
        }
        call(rdram, ctx, runtime, 0x13C308u, {obj, at});
        const uint32_t v0 = call(rdram, ctx, runtime, 0x126F20u, {target, at});
        ctx->f[2] = ctx->f[0];
        ctx->f[1] = FPU_ADD_S(reach, 2.0f);
        ctx->f[0] = FPU_ADD_S(ctx->f[1], 6.0f);
        ctx->f[0] = FPU_MUL_S(ctx->f[0], ctx->f[0]);
        if (!setCC(ctx, FPU_C_OLE_S(ctx->f[2], ctx->f[0])))
        {
            ret(ctx, v0);
            return;
        }
        ctx->f[0] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
        if (!setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[2])))
        {
            ret(ctx, v0);
            return;
        }
        call(rdram, ctx, runtime, 0x14B7A0u, {obj});
        g.st32(obj + 0x64, 1);
        g.st32(0x3384ECu, 1);
        ret(ctx, 1);
        return;
    }
    const uint32_t other = g.ld32(obj + 0x68);
    if (target == 0 || other == 0)
    {
        if (target != 0)
            setReg(ctx, 4, other);
        ret(ctx, engaged);
        return;
    }
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C330u, {other + 0x40});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(at + i, g.ld32(pos + i));
    setReg(ctx, 6, g.ld32(at + 8)); // a2: left by the copy
    const uint32_t v0 = call(rdram, ctx, runtime, 0x126F20u, {target, at});
    ctx->f[1] = FPU_ADD_S(reach, 2.0f);
    ctx->f[2] = 6.0f;
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    ctx->f[1] = FPU_MUL_S(ctx->f[1], ctx->f[1]);
    if (!setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[0])))
    {
        ret(ctx, v0);
        return;
    }
    call(rdram, ctx, runtime, 0x14B760u, {obj});
    g.st32(obj + 0x64, 0);
    retVoid(ctx);
}
