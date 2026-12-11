// 0x1E3E30 RegisterPluginA0BDesc(): registers the RenderWare plugin 0xA0B with 0x275CF8(&desc), the descriptor on the
// stack (0x50-byte frame, return address at +0x40): {0xA0B, size 0x10, 0x10, 0x1E3EC8, 0x1E3F18, 0x1E3EE0, 0x1E3F50,
// 0x1E3F78, 0x1E3BF0, 0x1E3D10, 0x1E3E20, 0, 0} (the callbacks are also left in v1 and a1-t3). Returns what it gives.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3E30, RegisterPluginA0BDesc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    g.st64(f.at(0x40), reg64(ctx, 31));
    static const uint32_t desc[13] = {0xA0Bu, 0x10u, 0x10u, 0x1E3EC8u, 0x1E3F18u, 0x1E3EE0u, 0x1E3F50u,
                                      0x1E3F78u, 0x1E3BF0u, 0x1E3D10u, 0x1E3E20u, 0u, 0u};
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
