// 0x14E2B8 Finish_14E2B8(obj, effects): tells the handle *0x6BEFC8 ({handle, obj} to func_1FF460 (0x1FF460),
// unless it is the "none" handle *0x701A70 or its +0 is 0), drops the table entry +0xB4 (func_10F220 (0x10F220)(obj +
// 8, ..)). With effects: func_10C500 (0x10C500)(*0x3382F0, +0xB0, obj + 8, &position +0x7C); for a radius +0xEC above
// 0
// a blast record (radius, -1 / +0xF0 and +0xF4 when +0xF4 is above 0, +0xF8, +0xFC, +0x100, +0x104, the position)
// goes to
// func_150D68 (0x150D68)(*0x3384FC, ..), and with +0xDC a callback block (0x14EE38, 0x14EEC0, obj) to func_165AB8
// (0x165AB8)(*0x338668, +0xDC, +0xE4, .., 8, 0) whose first word goes to func_165AF8 (0x165AF8). Then +0xD4 = 0,
// +0x14 =
// -1 and func_14F1D0 (0x14F1D0)(obj).
// PS2RECOMP-QUIRK: the compares follow IEEE rules as PS2Recomp's c.xx.s does (NaN never ordered, denormals not 0);
// the EE FPU has no NaN/Inf/denormals (see RECOMP_QUIRKS.md).
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

PS2X_DECOMP(0x14E2B8, Finish_14E2B8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), effects = arg(ctx, 1);
    const Frame frame(ctx, 0xC0);
    const uint32_t msg = frame.at(0), blast = frame.at(0x10), block = frame.at(0x60);
    const uint32_t handle = g.ld32(0x6BEFC8u);
    if (handle != g.ld32(0x701A70u) && g.ld32(handle) != 0)
    {
        g.st32(msg + 0, handle);
        g.st32(msg + 4, obj);
        call(rdram, ctx, runtime, 0x1FF460u, {msg, effects, handle});
    }
    const uint32_t entry = g.ld32(obj + 0xB4);
    if (entry != 0)
    {
        call(rdram, ctx, runtime, 0x10F220u, {obj + 8, entry});
        g.st32(obj + 0xB4, 0);
    }
    if (effects != 0)
    {
        for (uint32_t i = 0; i < 0xC; i += 4)
            g.st32(msg + i, g.ld32(obj + 0x7C + i));
        call(rdram, ctx, runtime, 0x10C500u, {g.ld32(0x3382F0u), g.ld32(obj + 0xB0), obj + 8, msg});
        ctx->f[2] = g.ldf(obj + 0xEC);
        ctx->f[1] = 0.0f;
        if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[2])))
        {
            ctx->f[3] = g.ldf(obj + 0xF4);
            ctx->f[0] = -1.0f;
            g.stf(blast + 0xC, ctx->f[1]);
            g.stf(blast + 0x10, ctx->f[0]);
            g.stf(blast + 0xC, ctx->f[2]);
            for (uint32_t at = 0x14; at < 0x2C; at += 4)
                g.stf(blast + at, ctx->f[1]);
            g.st32(blast + 0x2C, 0);
            g.st32(blast + 0x30, 0);
            g.st32(blast + 0x40, 0);
            g.st32(blast + 0x44, 0);
            g.st32(blast + 0x48, 0);
            if (setCC(ctx, FPU_C_OLT_S(ctx->f[1], ctx->f[3])))
            {
                ctx->f[0] = g.ldf(obj + 0xF0);
                g.stf(blast + 0x14, ctx->f[3]);
                g.stf(blast + 0x10, ctx->f[0]);
                g.st32(blast + 0x40, 1);
            }
            else
                g.st32(blast + 0x40, 0);
            ctx->f[0] = g.ldf(obj + 0xF8);
            g.stf(blast + 0x28, ctx->f[0]);
            ctx->f[1] = g.ldf(obj + 0xFC);
            for (uint32_t i = 0; i < 0xC; i += 4)
                g.st32(blast + i, g.ld32(obj + 0x7C + i));
            g.st32(blast + 0x44, g.ld32(obj + 0x100));
            g.stf(blast + 0x20, ctx->f[1]);
            g.st32(blast + 0x30, g.ld32(obj + 0x104));
            // a2 / a3: left by the loads and the copy
            setReg(ctx, 6, g.ld32(obj + 0x100));
            setReg(ctx, 7, g.ld32(obj + 0x84));
            call(rdram, ctx, runtime, 0x150D68u, {g.ld32(0x3384FCu), blast});
            const uint32_t user = g.ld32(obj + 0xDC);
            if (user != 0)
            {
                call(rdram, ctx, runtime, 0x3124F4u, {block, 0, 0x20});
                g.st32(block + 0, 0x14EE38u);
                g.st32(block + 4, 0x14EEC0u);
                g.st32(block + 0x1C, obj);
                const uint32_t list = call(rdram, ctx, runtime, 0x165AB8u,
                                           {g.ld32(0x338668u), g.ld32(obj + 0xDC), g.ld32(obj + 0xE4), block, 8, 0});
                call(rdram, ctx, runtime, 0x165AF8u, {g.ld32(0x338668u), g.ld32(list)});
            }
        }
    }
    ctx->f[0] = -1.0f;
    g.st32(obj + 0xD4, 0);
    g.stf(obj + 0x14, ctx->f[0]);
    call(rdram, ctx, runtime, 0x14F1D0u, {obj});
    retVoid(ctx);
}
