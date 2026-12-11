// 0x1C6280 Stop_1C6280(obj): runs 0x1AEF80(obj), stops the sound at +0x3B4 (0x1B6DF0), runs 0x1C5630(obj), clears
// the flags of the state at +0x44 (+0x1E0..+0x1EC, +0xF4, +0x2C, +0x1D0) and obj's +0x3D8, +0x3C8, +0x3C4, +0x3C0,
// +0x3BC, then sets +0x3DC / +0x3E0 to 0x1F3648(word 0x3398DC / 0x3398E0, 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C6280, Stop_1C6280, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1AEF80u, {});
    call(rdram, ctx, runtime, 0x1B6DF0u, {g.ld32(obj + 0x3B4u)});
    call(rdram, ctx, runtime, 0x1C5630u, {obj});
    for (uint32_t i = 4; i < 8; ++i)
        g.st32(g.ld32(obj + 0x44u) + 4u * i + 0x1D0u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0xF4u, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x2Cu, 0);
    g.st32(g.ld32(obj + 0x44u) + 0x1D0u, 0);
    for (uint32_t o : {0x3D8u, 0x3C8u, 0x3C4u, 0x3C0u, 0x3BCu})
        g.st32(obj + o, 0);
    g.st32(obj + 0x3DCu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3398DCu), 0u}));
    g.st32(obj + 0x3E0u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x3398E0u), 0u}));
    retVoid(ctx);
}
