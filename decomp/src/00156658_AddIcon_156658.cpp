// 0x156658 AddIcon_156658(obj, src, index): takes the first free icon slot (8 bytes at +0x4C: {icon, used +4}; slot 0
// when +0x50 is clear, else the first free of 1-4, else -1, which writes over +0x44 / +0x48 as the game does), looks up
// the icon "icon_%s" with src->+0's name (memset 0x3124F4, sprintf 0x313F10, func_1B44D0 0x1B44D0) into it and marks it
// used. With obj->+0x44 clear also sets the percentage +0x88 + 4 * index: 100 for a src of kind 10 (+0x54), else
// src->+0x58 / src->+0x60 * 100. Returns the slot.
#include "ps2x_decomp.h"
#include "upper_fpu.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x156658, AddIcon_156658, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_fpu;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), index = arg(ctx, 2);
    const uint32_t src = g.ld32(arg(ctx, 1));
    const Frame frame(ctx, 0xF0);
    const uint32_t used = obj + 0x50;
    int32_t slot = -1;
    if (g.ld32(used) == 0)
        slot = 0;
    else
    {
        for (int32_t i = 1; i < 5; ++i)
        {
            if (g.ld32(used + i * 8) == 0)
            {
                slot = i;
                break;
            }
        }
    }
    const uint32_t name = frame.at(0);
    call(rdram, ctx, runtime, 0x3124F4u, {name, 0, 0x80});
    call(rdram, ctx, runtime, 0x313F10u, {name, 0x692938u, src}); // "icon_%s"
    const uint32_t icon = call(rdram, ctx, runtime, 0x1B44D0u, {name});
    const uint32_t at = static_cast<uint32_t>(slot) * 8;
    g.st32(obj + at + 0x4C, icon);
    g.st32(used + at, 1);
    setReg(ctx, 4, obj + at);
    setReg(ctx, 5, 1);
    setReg(ctx, 3, used + at);
    if (g.ld32(obj + 0x44) != 0)
        return ret(ctx, static_cast<uint32_t>(slot));
    const uint32_t field = obj + index * 4 + 0x88;
    float percent;
    if (static_cast<int32_t>(g.ld32(src + 0x54)) == 10)
        percent = 100.0f;
    else
    {
        ctx->f[1] = cvtsw(static_cast<int32_t>(g.ld32(src + 0x60)));
        ctx->f[2] = 100.0f;
        percent = mul_s(div_s(cvtsw(static_cast<int32_t>(g.ld32(src + 0x58))), ctx->f[1]), 100.0f);
    }
    ctx->f[0] = percent;
    g.stf(field, percent);
    ret(ctx, static_cast<uint32_t>(slot));
}
