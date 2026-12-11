// 0x29F0A8 StdioStreambufConstruct(object, a, b, c) (C++ library): a streambuf-derived constructor: builds the base
// (0x29B7C0(object, 0)), sets the vtable (+0x50 = 0x6AD920), then runs 0x2A2B30(object), 0x2A2DB0(object, a) and
// 0x29F378(object, b, c); returns the object. (The game's exception clean-up code after it, 0x29B7F8 then a rethrow,
// is never reached by a normal call.)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29F0A8, StdioStreambufConstruct, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x50); // the game's stack frame: callees see the same stack addresses
    const uint32_t object = arg(ctx, 0), a = arg(ctx, 1), b = arg(ctx, 2), c = arg(ctx, 3);
    call(rdram, ctx, runtime, 0x29B7C0u, {object, 0});
    g.st32(object + 0x50u, 0x6AD920u);
    call(rdram, ctx, runtime, 0x2A2B30u, {object});
    call(rdram, ctx, runtime, 0x2A2DB0u, {object, a});
    call(rdram, ctx, runtime, 0x29F378u, {object, b, c});
    return ret(ctx, object);
}
