// 0x1CA628 InitSlots_1CA628(obj, source): stores source at +0x268 and fills obj's five 0x28-byte slots at +0x2C4:
// +0 = 0x174348(source, i), +4 = 0x174380(source, i), registered with 0x25E578(obj+0x2A0's, slot +0), the other
// words (+0xC to +0x24) cleared. v0 is what the game leaves (0, its loop test).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CA628, InitSlots_1CA628, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x268u, arg(ctx, 1));
    for (uint32_t i = 0; i < 5; ++i)
    {
        const uint32_t slot = obj + 0x2C4u + 0x28u * i;
        g.st32(slot + 0x0u, call(rdram, ctx, runtime, 0x174348u, {g.ld32(obj + 0x268u), i}));
        g.st32(slot + 0x4u, call(rdram, ctx, runtime, 0x174380u, {g.ld32(obj + 0x268u), i}));
        call(rdram, ctx, runtime, 0x25E578u, {g.ld32(obj + 0x2A0u), g.ld32(slot + 0x0u)});
        for (uint32_t o : {0xCu, 0x18u, 0x14u, 0x10u, 0x24u, 0x20u, 0x1Cu})
            g.st32(slot + o, 0);
    }
    ret(ctx, 0);
}
