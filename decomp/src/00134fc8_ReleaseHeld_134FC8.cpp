// 0x134FC8 ReleaseHeld_134FC8(obj): with a held object +0x1A34 in front (the facing +0x1A40 dotted with the
// position func_13C3C0 (0x13C3C0) is at least cos 5 degrees, the cosine *0x6B4698 worked out once with func_26C3A0
// (0x26C3A0)) and +0x1A54 set: the counter 3 goes up by one (func_17E428 (0x17E428) / func_17E440 (0x17E440)), the
// held object's method +0x30/+0x48 (obj, +0x1A50) is told, both are cleared, four sounds are set (func_19FF28
// (0x19FF28)(+0x320, +0x15E0 .. +0x15E8)), and +0x1874 = 1 (with +0x1860 = +0x1864 = 1 the first time).
// Returns what the code leaves in v0.
// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x134FC8, ReleaseHeld_134FC8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const Frame frame(ctx, 0x60);
    const uint32_t at = frame.at(0);
    if (g.ld32(obj + 0x1A34) == 0)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t pos = call(rdram, ctx, runtime, 0x13C3C0u, {obj});
    for (uint32_t i = 0; i < 0xC; i += 4)
        g.st32(at + i, g.ld32(pos + i));
    setReg(ctx, 4, g.ld32(at + 8)); // a0: left by the copy
    const uint32_t facing = obj + 0x1A40;
    ctx->f[1] = FPU_MUL_S(g.ldf(at + 0), g.ldf(facing + 0));
    ctx->f[2] = FPU_MUL_S(g.ldf(at + 4), g.ldf(facing + 4));
    ctx->f[0] = FPU_MUL_S(g.ldf(at + 8), g.ldf(facing + 8));
    ctx->f[1] = FPU_ADD_S(ctx->f[1], ctx->f[2]);
    const float dot = FPU_ADD_S(ctx->f[1], ctx->f[0]);
    uint32_t v0 = g.ld32(0x6B469Cu);
    if (v0 == 0)
    {
        ctx->f[12] = asFloat(0x3DB2B8C2u); // 5 degrees in radians
        call(rdram, ctx, runtime, 0x26C3A0u);
        v0 = 1;
        g.stf(0x6B4698u, ctx->f[0]);
        g.st32(0x6B469Cu, v0);
    }
    ctx->f[0] = g.ldf(0x6B4698u);
    if (!setCC(ctx, FPU_C_OLE_S(ctx->f[0], dot)))
    {
        ret(ctx, v0);
        return;
    }
    if (g.ld32(obj + 0x1A54) == 0)
    {
        setReg(ctx, 4, 3); // a0: set in the branch's delay slot
        ret(ctx, 0);
        return;
    }
    const uint32_t sounds = obj + 0x320;
    call(rdram, ctx, runtime, 0x17E428u, {3});
    const int32_t count = cvtWS(ctx->f[0]);
    ctx->f[1] = asFloat(static_cast<uint32_t>(count));
    ctx->f[12] = FPU_CVT_S_W(count + 1);
    call(rdram, ctx, runtime, 0x17E440u, {3});
    const uint32_t held = g.ld32(obj + 0x1A34);
    setReg(ctx, 7, held); // a3: the held object, left in a3
    const uint32_t vtable = g.ld32(held + 0x30);
    const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x48));
    const uint32_t method = g.ld32(vtable + 0x4C);
    setReg(ctx, 2, vtable);
    setReg(ctx, 3, method);
    call(rdram, ctx, runtime, method, {held + delta, obj, g.ld32(obj + 0x1A50)});
    g.st32(obj + 0x1A34, 0);
    g.st32(obj + 0x1A54, 0);
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15E0, 1});
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15D8, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15D0, 0});
    call(rdram, ctx, runtime, 0x19FF28u, {sounds, obj + 0x15E8, 0});
    const uint32_t was = g.ld32(obj + 0x1874);
    setReg(ctx, 3, 1);
    if (was == 0)
    {
        g.st32(obj + 0x1864, 1);
        g.st32(obj + 0x1860, 1);
    }
    g.st32(obj + 0x1874, 1);
    ret(ctx, was);
}
