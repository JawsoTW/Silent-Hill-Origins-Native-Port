// 0x193E90 MapPadButtons(pad): pad->+0x13C = the buttons in pad->+0x44 put in another order (0x1000 ->
// 1, 0x4000 -> 2, 0x8000 -> 4, 0x2000 -> 8, 0x10 -> 0x10, 0x40 -> 0x20, 0x80 -> 0x40, 0x20 -> 0x80, 0x800 -> 0x100,
// 0x100 -> 0x200, 4 -> 0x400, 8 -> 0x800); then works out (128 - the byte pad->+0x4F) / 128 and compares it with 0
// without using it (returns the byte, f0 = 128 - the byte)
#include "ps2x_decomp.h"
#include "ps2_runtime_macros.h"

// PS2RECOMP-QUIRK: float results round to nearest, as PS2Recomp's FPU macros do; the real EE FPU rounds toward
// zero (chops), so the last bit of a result can differ (see upper_fpu.h and RECOMP_QUIRKS.md).

PS2X_DECOMP(0x193E90, MapPadButtons, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t pad = arg(ctx, 0);
    static const uint32_t kMap[][2] = {{0x4000u, 2},   {0x8000u, 4},   {0x2000u, 8},   {0x10u, 0x10},
                                       {0x40u, 0x20},  {0x80u, 0x40},  {0x20u, 0x80},  {0x800u, 0x100},
                                       {0x100u, 0x200}, {0x4u, 0x400}, {0x8u, 0x800}};
    const bool first = (g.ld32(pad + 0x44) & 0x1000u) != 0;
    g.st32(pad + 0x13C, 0);
    if (first)
        g.st32(pad + 0x13C, 1);
    for (const auto &m : kMap)
        if (g.ld32(pad + 0x44) & m[0])
            g.st32(pad + 0x13C, g.ld32(pad + 0x13C) | m[1]);
    const uint8_t b = g.ld8(pad + 0x4F);
    const float centred = FPU_SUB_S(128.0f, FPU_CVT_S_W(static_cast<uint32_t>(b)));
    setCC(ctx, FPU_C_LT_S(0.0f, FPU_MUL_S(centred, asFloat(0x3C000000u))));
    ctx->f[0] = centred;
    ret(ctx, b);
}
