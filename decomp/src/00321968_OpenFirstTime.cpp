// 0x321968 OpenFirstTime (fd, a, b): -1 unless fd is 0; the first time, 0x322850(a) must work (else -1) and the done flag at 0x687540 is
// set; then returns 0x322780(a, b)
#include "decomp_d.h"

PS2X_DECOMP(0x321968, OpenFirstTime, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t a = arg(ctx, 1), b = arg(ctx, 2);
    if (reg64(ctx, 4) != 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (g.ld32(0x687540u) == 0)
    {
        jal(rdram, ctx, runtime, 0x322850u, {a});
        if (reg64(ctx, 2) == 0)
        {
            ret(ctx, 0xFFFFFFFFu);
            return;
        }
        g.st32(0x687540u, 1);
    }
    jal(rdram, ctx, runtime, 0x322780u, {a, b});
    retVoid(ctx);
}
