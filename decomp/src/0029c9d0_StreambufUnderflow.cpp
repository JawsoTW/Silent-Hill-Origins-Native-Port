// 0x29C9D0 StreambufUnderflow(buffer) (C++ library): __underflow(): the next character without taking it, or -1.
// A buffer still putting (flag 0x800) switches to getting first (0x29C708; -1 fails); the get area's next character
// when there is one; a buffer reading its backup area (flag 0x100) goes back to the main area (0x29C698) and tries
// again; then, with markers (+0x30), saves what they need (0x29C830; non-zero fails), or without them frees any
// backup area (+0x24, 0x29C7B8); and last asks the buffer's own underflow (vtable +0x50, slot +0x1C).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x29C9D0, StreambufUnderflow, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t buffer = arg(ctx, 0);
    if (g.ld32(buffer) & 0x800u)
    {
        if (static_cast<int32_t>(call(rdram, ctx, runtime, 0x29C708u)) == -1)
            return ret(ctx, 0xFFFFFFFFu);
    }
    uint32_t next = g.ld32(buffer + 4u);
    if (next < g.ld32(buffer + 8u))
        return ret(ctx, g.ld8(next));
    if (g.ld32(buffer) & 0x100u)
    {
        call(rdram, ctx, runtime, 0x29C698u, {buffer});
        next = g.ld32(buffer + 4u);
        if (next < g.ld32(buffer + 8u))
            return ret(ctx, g.ld8(next));
    }
    if (g.ld32(buffer + 0x30u) != 0)
    {
        if (call(rdram, ctx, runtime, 0x29C830u, {buffer}) != 0)
            return ret(ctx, 0xFFFFFFFFu);
    }
    else if (g.ld32(buffer + 0x24u) != 0)
        call(rdram, ctx, runtime, 0x29C7B8u, {buffer});
    call(rdram, ctx, runtime, g.ld32(g.ld32(buffer + 0x50u) + 0x1Cu), {buffer});
    ctx->pc = reg(ctx, 31);
}
