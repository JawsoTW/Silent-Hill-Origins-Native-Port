// 0x1524D8 HandleMessage_1524D8(obj, msg): msg = {id, data}. After DoNothing_13C2F0 (0x13C2F0): the id at 0x6F8880
// moves the level +0x48 by data->+4 (up when +0x44 is set, else down) and keeps it in 0..0.25; 0x6F8918 goes to
// func_152698 (0x152698)(obj, msg); 0x6B4548 sets +0x44 = data; 0x6BEFF8 and 0x6BEFE8 answer with +0x44 in msg+4;
// 0x6BEFF0 clears +0x44 and +0x48.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ. The c.lt.s compares follow IEEE rules (NaN, Inf, denormals)
// where the EE has none (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x1524D8, HandleMessage_1524D8, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), msg = arg(ctx, 1);
    const Frame frame(ctx, 0x30);
    call(rdram, ctx, runtime, 0x13C2F0u);
    const uint32_t id = g.ld32(msg);
    if (id == g.ld32(0x6F8880u))
    {
        const uint32_t up = g.ld32(obj + 0x44), data = g.ld32(msg + 4);
        const float level = g.ldf(obj + 0x48), by = g.ldf(data + 4);
        float v = up != 0 ? add_s(level, by) : sub_s(level, by);
        ctx->f[2] = 0.25f;
        ctx->f[1] = 0.0f;
        g.stf(obj + 0x48, v);
        if (lt_s(0.25f, v))
            v = 0.25f;
        else if (lt_s(v, 0.0f))
            v = 0.0f;
        ctx->f[0] = v;
        g.stf(obj + 0x48, v);
        return ret(ctx, up);
    }
    if (id == g.ld32(0x6F8918u))
    {
        call(rdram, ctx, runtime, 0x152698u, {obj, msg});
        return retVoid(ctx);
    }
    if (id == g.ld32(0x6B4548u))
    {
        const uint32_t data = g.ld32(msg + 4);
        g.st32(obj + 0x44, data);
        return ret(ctx, data);
    }
    if (id == g.ld32(0x6BEFF8u) || id == g.ld32(0x6BEFE8u))
    {
        const uint32_t value = g.ld32(obj + 0x44);
        g.st32(msg + 4, value);
        return ret(ctx, value);
    }
    if (id == g.ld32(0x6BEFF0u))
    {
        g.st32(obj + 0x48, 0);
        g.st32(obj + 0x44, 0);
    }
    ret(ctx, 0x6C0000u);
}
