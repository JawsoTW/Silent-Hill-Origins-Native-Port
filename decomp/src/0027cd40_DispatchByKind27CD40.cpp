// 0x27CD40 (a, object, c, d): picks the call by the object's kind (+0x18): 1 -> 0x27A030(a, object, object, c, d),
// 3 -> 0x27B1F0(a, object, object, c, d), 4 -> 0x27AB90(a, object, c, d), 5 -> 0x27B1F0(a, copy, object, c, d) where
// copy is a 16-byte copy (on the stack) of what 0x254CF0 gives for the object's +0. Any other kind does nothing.
// Always returns a.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x27CD40, DispatchByKind27CD40, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x60); // the game's stack frame: callees see the same stack addresses
    const uint32_t a = arg(ctx, 0), object = arg(ctx, 1), c = arg(ctx, 2), d = arg(ctx, 3);
    switch (g.ld32(object + 0x18u))
    {
    case 1:
        call(rdram, ctx, runtime, 0x27A030u, {a, object, object, c, d});
        break;
    case 3:
        call(rdram, ctx, runtime, 0x27B1F0u, {a, object, object, c, d});
        break;
    case 4:
        call(rdram, ctx, runtime, 0x27AB90u, {a, object, c, d});
        break;
    case 5:
    {
        const uint32_t from = call(rdram, ctx, runtime, 0x254CF0u, {g.ld32(object)});
        const uint32_t copy = stackFrame.at(0);
        g.stu64(copy, g.ldu64(from)); // ldl/ldr, sdl/sdr: any alignment
        g.stu64(copy + 8u, g.ldu64(from + 8u));
        call(rdram, ctx, runtime, 0x27B1F0u, {a, copy, object, c, d});
        break;
    }
    default:
        break;
    }
    return ret(ctx, a);
}
