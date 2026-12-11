// 0x1C4B48 Init_1C4B48(obj): runs 0x1B5D10(obj); looks up the names at +0x2EC / +0x2F0 (if set) and the ones in
// words 0x33986C / 0x339870 with 0x1F3648(name, 0) into +0x2F4, +0x2F8, +0x2FC, +0x300; +0x2D0 = 0x1B25F0(+0x44's,
// +0x2D4's); with kind 8 (+0x2D8) the state's +0x14C is set to 1; then +0x2E8 = 0x1C4DB0(obj), handed to
// 0x1C4F48(obj, it).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4B48, Init_1C4B48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x1B5D10u, {});
    if (g.ld32(obj + 0x2ECu) != 0)
        g.st32(obj + 0x2F4u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x2ECu), 0u}));
    if (g.ld32(obj + 0x2F0u) != 0)
        g.st32(obj + 0x2F8u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(obj + 0x2F0u), 0u}));
    g.st32(obj + 0x2FCu, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x33986Cu), 0u}));
    g.st32(obj + 0x300u, call(rdram, ctx, runtime, 0x1F3648u, {g.ld32(0x339870u), 0u}));
    g.st32(obj + 0x2D0u, call(rdram, ctx, runtime, 0x1B25F0u, {g.ld32(obj + 0x44u), g.ld32(obj + 0x2D4u)}));
    if (g.ld32(obj + 0x2D8u) == 8)
        g.st32(g.ld32(obj + 0x44u) + 0x14Cu, 1);
    const uint32_t made = call(rdram, ctx, runtime, 0x1C4DB0u, {obj});
    g.st32(obj + 0x2E8u, made);
    call(rdram, ctx, runtime, 0x1C4F48u, {obj, made});
    retVoid(ctx);
}
