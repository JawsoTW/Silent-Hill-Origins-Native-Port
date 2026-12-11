// 0x158930 FadeLights158930(obj, dt f12): for 8 slots from the index obj->+0 (wrapping at GetField4_1590C8
// (0x1590C8)(obj->+4)): a light level (the float +4 of the slot's 0x20-byte entry at obj->+8) above 0 drops by dt *
// 0.75, not below 0, and the slot's colour in GetField8_1590C0 (0x1590C0)(obj->+4) (0x50 bytes each, RGBA at +0x40)
// becomes level * 255 in R, G and B with alpha 0xFF; returns what the last step left in v0 (f0 too)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x158930, FadeLights158930, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x90u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float dt = farg(ctx, 0);
    uint32_t v0 = 0;
    for (int32_t i = 0; i < 8;)
    {
        int32_t slot = static_cast<int32_t>(g.ld32(obj)) + i;
        if (!(slot < static_cast<int32_t>(call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(obj + 4)}))))
            slot -= static_cast<int32_t>(call(rdram, ctx, runtime, 0x1590C8u, {g.ld32(obj + 4)}));
        ++i;
        const uint32_t colours = call(rdram, ctx, runtime, 0x1590C0u, {g.ld32(obj + 4)});
        v0 = colours;
        const uint32_t e = g.ld32(obj + 8) + (static_cast<uint32_t>(slot) << 5);
        const uint32_t c = colours + static_cast<uint32_t>(slot) * 0x50u;
        const float level = g.ldf(e + 4);
        if (!setCC(ctx, FPU_C_LT_S(0.0f, level)))
            continue;
        g.stf(e + 4, FPU_SUB_S(level, FPU_MUL_S(dt, 0.75f)));
        const float now = g.ldf(e + 4);
        const float f0 = setCC(ctx, FPU_C_LT_S(0.0f, now)) ? g.ldf(e + 4) : asFloat(0);
        const float scaled = FPU_MUL_S(f0, 255.0f);
        g.stf(e + 4, f0);
        g.st8(c + 0x43, 0xFF);
        v0 = static_cast<uint32_t>(cvtWS(scaled)) & 0xFFu;
        g.st8(c + 0x42, static_cast<uint8_t>(v0));
        g.st8(c + 0x40, static_cast<uint8_t>(v0));
        g.st8(c + 0x41, static_cast<uint8_t>(v0));
        ctx->f[0] = f0;
    }
    ret(ctx, v0);
}
