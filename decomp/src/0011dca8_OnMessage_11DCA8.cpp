// 0x11DCA8 OnMessage_11DCA8(obj, msg): the link camera's message handler; msg = {id, data}. After
// HandleMessage_111A68 (0x111A68): 0x6B4500 links obj between two parts (data: part ids +0 / +4 on the objects +0x24
// /
// +0x28, CallFindIndex16_101A20 (0x101A20), Entry64AtEC_101A60 (0x101A60) into +0x120 / +0x124), steps it there
// (GetPart40_13C330 (0x13C330), GetPart30_13C3C0 (0x13C3C0), TryStep_11E270 (0x11E270)), aims it (LookAtTarget_11E618
// (0x11E618)), sets +0xD8 = the distance between +0xE0 and +0xF0, +0xDC = the angle in degrees of +0xD4 over it
// (_26C020
// (0x26C020)), +0x118 / +0x11C = the distance times the sines (Sinf26C590_26C590 (0x26C590)) of data +0x10 plus +0x1C
// /
// +0x20 degrees, sets the view, look and clamp (SetView_11ED20 (0x11ED20), SetLookA4_11EE28 (0x11EE28),
// SetClampedBC_11EEF8 (0x11EEF8)) from data +0x10 / +0x14 / +0x18, calls its vtable +0x34 slot 0x40 method (0, 0.0),
// joins the list at 0x33830C (Add_113BA8 (0x113BA8)) and sets +0x128 = 1. 0x6B4508 unlinks (Remove_113C58 (0x113C58),
// three 0x18-byte clears, memset_3124F4 (0x3124F4)); 0x6B44F0 / 0x6B44F8 / 0x6B44E8 set the view / look / clamp (the
// clamp only when its first value is above 0) from the two floats at data. Leaves v0 as the original does.
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).PS2RECOMP-QUIRK: float results round to nearest, as
// PS2Recomp's FPU macros do; the real EE FPU rounds toward zero
// (chops), so the last bit of a result can differ (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x11DCA8, OnMessage_11DCA8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0xD0);
    call(rdram, ctx, runtime, 0x111A68u, {obj, msg});
    const uint32_t id = g.ld32(msg + 0);
    const uint32_t kList = 0x33830Cu;
    if (id == g.ld32(0x6B4500u))
    {
        const uint32_t link = g.ld32(msg + 4);
        if (link == 0 || g.ld32(link + 0x24) == 0)
        {
            ret(ctx, 0x6B0000u); // v0: left from a lui
            return;
        }
        if (g.ld32(link + 0x28) == 0)
        {
            ret(ctx, 0);
            return;
        }
        const uint32_t first = call(rdram, ctx, runtime, 0x101A20u, {g.ld32(link + 0x24), g.ld32(link + 0)});
        const uint32_t second = call(rdram, ctx, runtime, 0x101A20u, {g.ld32(link + 0x28) + 0x40, g.ld32(link + 4)});
        g.st32(obj + 0x120, call(rdram, ctx, runtime, 0x101A60u, {g.ld32(link + 0x24), first}));
        const uint32_t secondEntry = call(rdram, ctx, runtime, 0x101A60u, {g.ld32(link + 0x28) + 0x40, second});
        g.st32(obj + 0x124, secondEntry);
        if (g.ld32(obj + 0x120) == 0 || secondEntry == 0)
        {
            ret(ctx, g.ld32(obj + 0x120));
            return;
        }
        g.st32(obj + 0x110, g.ld32(link + 0x24));
        g.st32(obj + 0x114, g.ld32(link + 0x28));
        // three points (12 bytes each) on the stack, then copied once more for the step
        auto keep = [&](uint32_t at, uint32_t from) {
            for (uint32_t o = 0; o < 12; o += 4)
                g.st32(at + o, g.ld32(from + o));
        };
        keep(frame.at(0x00), call(rdram, ctx, runtime, 0x13C330u, {g.ld32(link + 0x24)}));
        keep(frame.at(0x10), call(rdram, ctx, runtime, 0x13C3C0u, {g.ld32(link + 0x24)}));
        setReg64(ctx, 7, g.ld64(frame.at(0x10))); // a3 / t0: left by the copy
        setReg(ctx, 8, g.ld32(frame.at(0x18)));
        keep(frame.at(0x20), call(rdram, ctx, runtime, 0x13C330u, {g.ld32(link + 0x28) + 0x40}));
        keep(frame.at(0x30), frame.at(0x00));
        keep(frame.at(0x40), frame.at(0x10));
        keep(frame.at(0x50), frame.at(0x20));
        setReg(ctx, 8, g.ld32(frame.at(0x58)));
        ctx->f[12] = g.ldf(link + 0x8);
        ctx->f[13] = g.ldf(link + 0xC);
        if (call(rdram, ctx, runtime, 0x11E270u, {obj, frame.at(0x30), frame.at(0x40), frame.at(0x50)}) == 0)
        {
            ret(ctx, 0);
            return;
        }
        call(rdram, ctx, runtime, 0x11E618u, {obj});
        // the distance from +0xE0 to +0xF0
        const uint32_t gap = frame.at(0x40), gapCopy = frame.at(0x30);
        for (uint32_t o = 0; o < 12; o += 4)
            g.stf(gap + o, FPU_SUB_S(g.ldf(obj + 0xF0 + o), g.ldf(obj + 0xE0 + o)));
        keep(gapCopy, gap);
        const float x = g.ldf(gapCopy + 0), y = g.ldf(gapCopy + 4), z = g.ldf(gapCopy + 8);
        const float dist = FPU_SQRT_S(FPU_ADD_S(FPU_ADD_S(FPU_MUL_S(x, x), FPU_MUL_S(y, y)), FPU_MUL_S(z, z)));
        g.stf(obj + 0xD8, dist);
        if (dist == 0.0f)
            ctx->fcr31 |= 0x100000u; // div.s by 0: the DZ flag
        ctx->f[12] = FPU_DIV_S(g.ldf(obj + 0xD4), dist);
        setReg64(ctx, 4, g.ld64(gap)); // a0 / a1: left by the copy
        setReg(ctx, 5, g.ld32(gap + 8));
        call(rdram, ctx, runtime, 0x26C020u);
        g.stf(obj + 0xDC, FPU_MUL_S(ctx->f[0], asFloat(0x42652EE0u))); // to degrees
        const float kToRadians = asFloat(0x3C8EFA35u);
        const float base = g.ldf(link + 0x10);
        const float second2 = FPU_ADD_S(base, g.ldf(link + 0x20));
        ctx->f[12] = FPU_MUL_S(FPU_ADD_S(base, g.ldf(link + 0x1C)), kToRadians);
        call(rdram, ctx, runtime, 0x26C590u);
        const float sin1 = ctx->f[0];
        ctx->f[12] = FPU_MUL_S(second2, kToRadians);
        g.stf(obj + 0x118, FPU_MUL_S(g.ldf(obj + 0xD8), sin1));
        call(rdram, ctx, runtime, 0x26C590u);
        g.stf(obj + 0x11C, FPU_MUL_S(g.ldf(obj + 0xD8), ctx->f[0]));
        ctx->f[12] = g.ldf(link + 0x10);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x11ED20u, {obj});
        ctx->f[12] = g.ldf(link + 0x14);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x11EE28u, {obj});
        ctx->f[12] = g.ldf(link + 0x18);
        ctx->f[13] = 0.0f;
        call(rdram, ctx, runtime, 0x11EEF8u, {obj});
        ctx->f[12] = 0.0f;
        const uint32_t vtable = g.ld32(obj + 0x34);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x40));
        const uint32_t method = g.ld32(vtable + 0x44);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, method);
        call(rdram, ctx, runtime, method, {obj + delta, 0});
        call(rdram, ctx, runtime, 0x113BA8u, {g.ld32(kList), obj});
        g.st32(obj + 0x128, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(0x6B4508u))
    {
        if (g.ld32(obj + 0x128) == 0)
        {
            ret(ctx, 0x340000u); // v0: left from a lui
            return;
        }
        call(rdram, ctx, runtime, 0x113C58u, {g.ld32(kList), obj});
        for (uint32_t o : {0x8Cu, 0xA4u, 0xBCu})
            call(rdram, ctx, runtime, 0x3124F4u, {obj + o, 0, 0x18});
        for (uint32_t o : {0x128u, 0x118u, 0x11Cu, 0x120u, 0x124u})
            g.st32(obj + o, 0);
        retVoid(ctx);
        return;
    }
    // the three setters: two floats at data
    const uint32_t setter = id == g.ld32(0x6B44F0u) ? 0x11ED20u
                            : id == g.ld32(0x6B44F8u) ? 0x11EE28u
                            : id == g.ld32(0x6B44E8u) ? 0x11EEF8u : 0u;
    const uint32_t values = g.ld32(msg + 4);
    if (setter == 0 || values == 0)
    {
        ret(ctx, 0x6B0000u); // v0: left from a lui
        return;
    }
    ctx->f[12] = g.ldf(values + 0);
    if (setter == 0x11EEF8u)
    {
        ctx->f[0] = 0.0f;
        if (!setCC(ctx, FPU_C_LT_S(ctx->f[0], ctx->f[12])))
        {
            ret(ctx, 0x6B0000u);
            return;
        }
    }
    ctx->f[13] = g.ldf(values + 4);
    call(rdram, ctx, runtime, setter, {obj});
    retVoid(ctx);
}
