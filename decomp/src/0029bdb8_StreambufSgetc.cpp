// 0x29BDB8 StreambufSgetc(buffer) (C++ library, reached through a pointer): the next character without taking it:
// the byte at the get pointer (+4) while it is below the get end (+8), else StreambufUnderflow (0x29C9D0), whose -1
// gives -1, and otherwise the byte at the (new) get pointer.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29BDB8, StreambufSgetc, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t buffer = arg(ctx, 0);
    const uint32_t next = g.ld32(buffer + 4u);
    if (next < g.ld32(buffer + 8u))
        return ret(ctx, g.ld8(next));
    if (call(rdram, ctx, runtime, 0x29C9D0u, {buffer}) == 0xFFFFFFFFu)
        return ret(ctx, 0xFFFFFFFFu);
    return ret(ctx, g.ld8(g.ld32(buffer + 4u)));
}
