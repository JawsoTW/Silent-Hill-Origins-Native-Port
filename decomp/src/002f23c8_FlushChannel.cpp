// 0x2F23C8 FlushChannel (i): channel i (0x898 bytes each) of the table at 0x71B748: when +0x800 (bytes waiting) > 0 and +0x894 is 1,
// 0x2F67F0(i, channel + 0x400, waiting, 1) must work (else 0); then +0x894 = 0 and 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F23C8, FlushChannel, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t i = arg(ctx, 0);
    const uint32_t ch = 0x71B748u + i * 0x898u;
    const uint32_t waiting = g.ld32(ch + 0x800);
    if (static_cast<int32_t>(waiting) > 0 && g.ld32(ch + 0x894) == 1)
    {
        jal(rdram, ctx, runtime, 0x2F67F0u, {i, ch + 0x400, waiting, 1u});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    g.st32(0x71B748u + i * 0x898u + 0x894, 0);
    ret(ctx, 1);
}
