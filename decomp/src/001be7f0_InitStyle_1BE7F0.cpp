// 0x1BE7F0 InitStyle_1BE7F0(style): vtable +0xF8 = 0x69D700, +0xE8 = 0.2, +0xEC = 5.0, +0xDC/+0xE0/+0xE4/+0xF0
// cleared, and the first 0xDC bytes copied from the defaults at 0x339330. Returns style (f0 = 0.2).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE7F0, InitStyle_1BE7F0, ps2x_decomp::Leaf)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t style = arg(ctx, 0);
    const uint32_t kDefaults = 0x339330u;
    g.st32(style + 0xF8u, 0x69D700u);
    g.stf(style + 0xE8u, asFloat(0x3E4CCCCDu));
    g.stf(style + 0xECu, 5.0f);
    g.st32(style + 0xDCu, 0);
    g.st32(style + 0xE0u, 0);
    g.st32(style + 0xE4u, 0);
    g.st32(style + 0xF0u, 0);
    for (uint32_t k = 0; k < 0xDCu; k += 4)
        g.st32(style + k, g.ld32(kDefaults + k));
    ctx->f[0] = asFloat(0x3E4CCCCDu);
    ctx->f[1] = 5.0f;
    setReg64(ctx, 3, g.ld64(kDefaults + 0xC0u));
    ret(ctx, style);
}
