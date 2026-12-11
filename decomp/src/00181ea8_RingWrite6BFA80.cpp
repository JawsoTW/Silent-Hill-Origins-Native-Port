// 0x181EA8 RingWrite6BFA80(unused, req): copies req's data (req->+8, req->+0xC bytes) into the 0x30000
// byte ring at the word at 0x6BFA80 (write position 0x6BFA84, read position 0x6BFA88; the space is read - write,
// plus 0x30000 when that is below 0, and a full 0x30000 when they are equal and the read position is the word at
// 0x6BFA8C): 0 when it does not fit; else 0x1D7F70(uncached destination, source, n), in two parts when it wraps,
// and the write position moves on; returns 1
#include "ps2x_decomp.h"

PS2X_DECOMP(0x181EA8, RingWrite6BFA80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x70u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t req = arg(ctx, 1);
    const uint32_t rd = g.ld32(0x6BFA88u), wr = g.ld32(0x6BFA84u);
    int32_t space = static_cast<int32_t>(rd - wr);
    if (space < 0)
        space += 0x30000;
    if (space == 0)
        space = (rd ^ g.ld32(0x6BFA8Cu)) != 0 ? 0 : 0x30000;
    const int32_t size = static_cast<int32_t>(g.ld32(req + 0xC));
    if (space < size)
    {
        ret(ctx, 0);
        return;
    }
    const uint32_t base = g.ld32(0x6BFA80u);
    const int32_t over = static_cast<int32_t>(wr - base + static_cast<uint32_t>(size) + 0xFFFD0000u);
    if (over <= 0)
    {
        const uint32_t from = g.ld32(req + 8);
        call(rdram, ctx, runtime, 0x1D7F70u, {(wr & 0x0FFFFFFFu) | 0x20000000u, from, static_cast<uint32_t>(size)});
        g.st32(0x6BFA84u, g.ld32(0x6BFA84u) + g.ld32(req + 0xC));
        ret(ctx, 1);
        return;
    }
    call(rdram, ctx, runtime, 0x1D7F70u,
         {(wr & 0x0FFFFFFFu) | 0x20000000u, g.ld32(req + 8), static_cast<uint32_t>(size - over)});
    const uint32_t base2 = g.ld32(0x6BFA80u);
    call(rdram, ctx, runtime, 0x1D7F70u,
         {(base2 & 0x0FFFFFFFu) | 0x20000000u, g.ld32(req + 8) + (g.ld32(req + 0xC) - static_cast<uint32_t>(over)),
          static_cast<uint32_t>(over)});
    g.st32(0x6BFA84u, g.ld32(0x6BFA80u) + static_cast<uint32_t>(over));
    ret(ctx, 1);
}
