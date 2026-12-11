// 0x1C81F0 Stop_1C81F0(obj): runs 0x1AEF80(obj), stops the sound at +0x260 (if any, 0x1B6DF0(sound, 4)), clears the
// flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0) and resets obj's timers (+0x274, +0x280,
// +0x27C, +0x268, +0x270 = 0; +0x288 = the float at 0x339914). v0 is the state pointer, f0 that float.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C81F0, Stop_1C81F0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    if (g.ld32(obj + 0x260u) != 0)
        call(rdram, ctx, runtime, 0x1B6DF0u, {g.ld32(obj + 0x260u), 4u});
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 0);
    const uint32_t state = g.ld32(obj + 0x44u);
    g.st32(state + 0x1D0u, 0);
    ctx->f[0] = g.ldf(0x339914u);
    g.st32(obj + 0x274u, 0);
    g.stf(obj + 0x288u, ctx->f[0]);
    for (uint32_t o : {0x280u, 0x27Cu, 0x268u, 0x270u})
        g.st32(obj + o, 0);
    setReg(ctx, 3, 0x340000u); // the game's registers (lui base, loop counter and test)
    setReg(ctx, 4, 0);
    setReg(ctx, 5, 8);
    ret(ctx, state);
}
