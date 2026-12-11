// 0x1E3260 RegisterPlugin44A07195(): registers the RenderWare plugin 0x44A07195 with 0x275CF8(&desc), the descriptor
// on the stack (0x50-byte frame, return address at +0x40): {0x44A07195, size 0x30, 0x30, 0x1E2BB8, 0x1E2D20,
// 0x1E3300, 0x1E30E0, 0x1E2F38, 0x1E33F8, 0x1E3338, 0x1E34B8, 0, 0} (the callbacks are also left in v1 and a1-t3).
// Returns 1 if it worked, else 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1E3260, RegisterPlugin44A07195, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame f(ctx, 0x50);
    g.st64(f.at(0x40), reg64(ctx, 31));
    static const uint32_t desc[13] = {0x44A07195u, 0x30u, 0x30u, 0x1E2BB8u, 0x1E2D20u, 0x1E3300u, 0x1E30E0u,
                                      0x1E2F38u, 0x1E33F8u, 0x1E3338u, 0x1E34B8u, 0u, 0u};
    for (uint32_t i = 0; i < 13; ++i)
        g.st32(f.at(i * 4u), desc[i]);
    setReg(ctx, 2, desc[0]);
    setReg(ctx, 3, desc[3]);
    for (int r = 5; r <= 11; ++r)
        setReg(ctx, r, desc[r - 1]);
    setReg(ctx, 12, desc[1]);
    setReg(ctx, 4, f.at(0));
    call(rdram, ctx, runtime, 0x275CF8u);
    ret(ctx, reg64(ctx, 2) != 0 ? 1u : 0u);
}
