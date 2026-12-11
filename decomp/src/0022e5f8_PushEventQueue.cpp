// 0x22E5F8 PushEventQueue(event): appends event to the ring buffer of words at 0x6B3F0C (write index halfword
// 0x6B3F12, read index 0x6B3F10, size halfword gp-0x7BFA). A write index that reaches the size wraps the saved
// index at gp-0x715E to 0. When the buffer is then full (read == write), it moves the read index on by half the size
// (gp-0x715E, wrapping) and flushes with 0x22DCE8 before restoring the indices. v0 is left as the game leaves it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x22E5F8, PushEventQueue, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30);
    const uint32_t gp = reg(ctx, 28);
    const uint32_t index = g.ld16(0x6B3F12u);
    const uint32_t buffer = g.ld32(0x6B3F0Cu);
    g.st16(0x6B3F12u, static_cast<uint16_t>(index + 1));
    g.st32((index << 2) + buffer, arg(ctx, 0));
    const uint32_t size = g.ld16(gp - 0x7BFAu);
    if (g.ld16(0x6B3F12u) == size)
        g.st16(gp - 0x715Eu, 0);
    const uint32_t head = g.ld16(0x6B3F10u);
    const uint32_t tail = g.ld16(0x6B3F12u);
    setReg(ctx, 6, size);
    setReg(ctx, 5, size);
    setReg(ctx, 4, head);
    if (head != tail)
        return ret(ctx, tail);
    const uint32_t moved = head + (size >> 1);
    setReg(ctx, 3, size >> 1);
    setReg(ctx, 4, moved);
    g.st16(gp - 0x715Eu, static_cast<uint16_t>(moved));
    if (!((moved & 0xFFFF) < size))
        g.st16(0x6B3F12u, static_cast<uint16_t>(moved - size));
    const uint32_t saved = g.ld16(gp - 0x715Eu);
    call(rdram, ctx, runtime, 0x22DCE8u);
    g.st16(0x6B3F10u, static_cast<uint16_t>(saved));
    g.st16(0x6B3F12u, static_cast<uint16_t>(tail));
    ctx->pc = reg(ctx, 31);
}
