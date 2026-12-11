// 0x322780 TtyRead (buf, n): reads up to n characters from the TTY channel (record at 0x729C28): for each, waits until the channel has
// one (+4 set), copies the byte at the channel's read pointer (+8) to buf and advances it (0x322430(channel)); stops
// after a newline or carriage return; returns the count
#include "decomp_d.h"

PS2X_DECOMP(0x322780, TtyRead, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x60u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t buf = arg(ctx, 0);
    const int32_t n = static_cast<int32_t>(arg(ctx, 1));
    int32_t count = 0;
    while (count < n)
    {
        const uint32_t at = buf + static_cast<uint32_t>(count);
        ++count;
        const uint32_t channel = g.ld32(0x729C28u);
        while (g.ld32(channel + 4) == 0)
        {
            pollStop(rdram, ctx, runtime); // port 5510: a safe point, as the game's loop has
        }
        const uint32_t ch = g.ld32(0x729C10u + 0x18);
        g.st8(at, g.ld8(g.ld32(ch + 8)));
        jal(rdram, ctx, runtime, 0x322430u, {g.ld32(0x729C10u + 0x18)});
        const int8_t c = static_cast<int8_t>(g.ld8(at));
        if (c == 10 || c == 13)
            break;
    }
    ret(ctx, static_cast<uint32_t>(count));
}
