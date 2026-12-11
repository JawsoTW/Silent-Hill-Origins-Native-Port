// 0x3051B0 PushNew16 (list): n = 0x303370(16) (an allocation); with n: n's +4 +0 +0xC = 0, n->+8 = *list, *list = n,
// returns n; else 0
#include "decomp_d.h"

PS2X_DECOMP(0x3051B0, PushNew16, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t list = arg(ctx, 0);
    const uint32_t n = jal(rdram, ctx, runtime, 0x303370u, {0x10u});
    if (n == 0)
    {
        ret(ctx, 0);
        return;
    }
    g.st32(n + 4, 0);
    g.st32(n, 0);
    g.st32(n + 0xC, 0);
    g.st32(n + 8, g.ld32(list));
    g.st32(list, n);
    ret(ctx, n);
}
