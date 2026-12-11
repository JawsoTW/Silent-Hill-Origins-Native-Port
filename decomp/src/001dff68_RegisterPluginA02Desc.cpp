// 0x1DFF68 RegisterPluginA02Desc(): registers the RenderWare plugin 0xA02 with 0x275CF8(&desc), the descriptor on the
// stack (0x50-byte frame, return address at +0x40): {0xA02, size 0x18, 0x18, 0x1E0000, 0x1E0178, 0x1E0090, 0x1E0208,
// 0x1E0250, 0x1DFC88, 0x1DFDF0, 0x1DFF58, 0, 0} (the callbacks are also left in v1 and a1-t3). Returns what it gives.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DFF68, RegisterPluginA02Desc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    g.st64(f.at(0x40), reg64(ctx, 31));
    static const uint32_t desc[13] = {0xA02u, 0x18u, 0x18u, 0x1E0000u, 0x1E0178u, 0x1E0090u, 0x1E0208u,
                                      0x1E0250u, 0x1DFC88u, 0x1DFDF0u, 0x1DFF58u, 0u, 0u};
    for (uint32_t i = 0; i < 13; ++i)
        g.st32(f.at(i * 4u), desc[i]);
    setReg(ctx, 2, desc[0]);
    setReg(ctx, 3, desc[3]);
    for (int r = 5; r <= 11; ++r)
        setReg(ctx, r, desc[r - 1]);
    setReg(ctx, 12, desc[1]);
    setReg(ctx, 4, f.at(0));
    call(rdram, ctx, runtime, 0x275CF8u);
    retVoid(ctx);
}
