// 0x13DC90 OnMessage_13DC90(obj, msg): after the base handler CallThenOnPart4C_13BA18 (0x13BA18) the message
// id (*msg) picks: the update id at 0x6F8880 runs the level +0x4C (func_107B68 (0x107B68) reads it; while it is not
// held
// (+0xE4) and has reached +0xDC with +0xE0 clear, it is wound back by +0xDC - +0xD8 but not past +0xD8
// (SetLevel_107B70
// (0x107B70)), +0x80 = 0, and when the range is under 0.001 +0xE0 = 1 and func_1074A0 (0x1074A0) runs), then
// func_107F58
// (0x107F58)(+0xE8) while +0xE0 is clear. +0xEC resets the level (Reset_107C40 (0x107C40)) and clears +0xE0 / +0xE4;
// +0xF4
// holds it, +0xFC holds it at +0xDC (both reset first when +0xE0 was set); both and +0xEC set +0x80. +0x104 copies
// the
// message's matrix (msg + 4) into the frame +0x40 (func_2264B8 (0x2264B8)); +0x10C / +0x114 call ForEachChild_13BBC0
// (0x13BBC0)(obj, +0xC4, 0 / 1).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x13DC90, OnMessage_13DC90, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13BA18u, {obj, msg});
    const uint32_t id = g.ld32(msg);
    const uint32_t level = obj + 0x4C;
    uint32_t v0 = 0;
    if (id == g.ld32(0x6F8880u))
    {
        call(rdram, ctx, runtime, 0x107B68u, {level});
        ctx->f[12] = ctx->f[0];
        float at = ctx->f[12];
        v0 = g.ld32(obj + 0xE4);
        if (v0 == 0)
        {
            ctx->f[0] = g.ldf(obj + 0xDC);
            if (setCC(ctx, FPU_C_OLE_S(ctx->f[0], at)) && (v0 = g.ld32(obj + 0xE0)) == 0)
            {
                g.st32(level + 0x34, 0);
                const float top = g.ldf(obj + 0xDC), bottom = g.ldf(obj + 0xD8);
                ctx->f[0] = FPU_SUB_S(top, bottom);
                at = FPU_SUB_S(at, ctx->f[0]);
                if (setCC(ctx, FPU_C_OLT_S(top, at)))
                    at = bottom;
                ctx->f[12] = at;
                call(rdram, ctx, runtime, 0x107B70u, {level});
                ctx->f[12] = g.ldf(obj + 0xD8);
                ctx->f[0] = FPU_SUB_S(g.ldf(obj + 0xDC), ctx->f[12]);
                ctx->f[1] = asFloat(0x3A83126Fu); // 0.001
                v0 = 1;
                if (setCC(ctx, FPU_C_OLT_S(ctx->f[0], ctx->f[1])))
                {
                    g.st32(obj + 0xE0, 1);
                    v0 = call(rdram, ctx, runtime, 0x1074A0u, {level});
                }
            }
        }
        const uint32_t next = g.ld32(obj + 0xE8);
        setReg(ctx, 4, next);
        if (next != 0)
        {
            v0 = g.ld32(obj + 0xE0);
            if (v0 == 0)
                v0 = call(rdram, ctx, runtime, 0x107F58u, {next});
        }
        ret(ctx, v0);
        return;
    }
    if (id == g.ld32(obj + 0xEC))
    {
        call(rdram, ctx, runtime, 0x107C40u, {level});
        g.st32(obj + 0xE0, 0);
        g.st32(obj + 0xE4, 0);
        g.st32(level + 0x34, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0xF4))
    {
        if (g.ld32(obj + 0xE0) != 0)
        {
            g.st32(obj + 0xE0, 0);
            call(rdram, ctx, runtime, 0x107C40u, {level});
        }
        g.st32(obj + 0xE4, 1);
        g.st32(level + 0x34, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0xFC))
    {
        if (g.ld32(obj + 0xE0) != 0)
        {
            g.st32(obj + 0xE0, 0);
            call(rdram, ctx, runtime, 0x107C40u, {level});
        }
        ctx->f[12] = g.ldf(obj + 0xDC);
        call(rdram, ctx, runtime, 0x107B70u, {level});
        g.st32(obj + 0xE4, 1);
        g.st32(level + 0x34, 1);
        ret(ctx, 1);
        return;
    }
    if (id == g.ld32(obj + 0x104))
    {
        const uint32_t from = g.ld32(msg + 4), to = g.ld32(obj + 0x40) + 0x10;
        for (uint32_t i = 0; i < 0x40; i += 4)
            g.st32(to + i, g.ld32(from + i));
        // a1 .. a3: left by the 64-bit copy
        setReg64(ctx, 5, static_cast<uint64_t>(g.ld32(from + 0x28 + 4)) << 32 | g.ld32(from + 0x28));
        setReg64(ctx, 6, static_cast<uint64_t>(g.ld32(from + 0x30 + 4)) << 32 | g.ld32(from + 0x30));
        setReg64(ctx, 7, static_cast<uint64_t>(g.ld32(from + 0x38 + 4)) << 32 | g.ld32(from + 0x38));
        (static_cast<void>(call(rdram, ctx, runtime, 0x2264B8u, {g.ld32(obj + 0x40)})), retVoid(ctx));
        return;
    }
    if (id == g.ld32(obj + 0x10C))
    {
        (static_cast<void>(call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 0})), retVoid(ctx));
        return;
    }
    v0 = g.ld32(obj + 0x114);
    if (id == v0)
        v0 = call(rdram, ctx, runtime, 0x13BBC0u, {obj, g.ld32(obj + 0xC4), 1});
    ret(ctx, v0);
}
