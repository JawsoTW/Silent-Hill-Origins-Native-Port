// 0x2F1AA0 TakeResult70F100 (wait, &value, &extra): -1 when nothing is pending (0x70F100->+4 is 0); value = it; then waits on the semaphore at
// 0x70F628 (0x321360) or, without wait, polls it (0x321370; 0 when that fails); extra = +8, value = +4 again, +4 cleared; 1
#include "decomp_d.h"

PS2X_DECOMP(0x2F1AA0, TakeResult70F100, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t value = arg(ctx, 1), extra = arg(ctx, 2);
    const uint32_t res = 0x70F100u;
    const uint32_t pending = g.ld32(res + 4);
    if (pending == 0)
    {
        ret(ctx, 0xFFFFFFFFu);
        return;
    }
    if (value != 0)
        g.st32(value, pending);
    if (reg64(ctx, 4) == 0)
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x70F628u)});
    else
    {
        const uint32_t r = jal(rdram, ctx, runtime, 0x321370u, {g.ld32(0x70F628u)});
        // PS2RECOMP-QUIRK: bltz on the result tests only its low 32 bits here; the real EE tests the whole 64-bit register
        if (static_cast<int32_t>(r) < 0)
        {
            ret(ctx, 0);
            return;
        }
    }
    if (extra != 0)
        g.st32(extra, g.ld32(res + 8));
    if (value != 0)
        g.st32(value, g.ld32(res + 4));
    g.st32(res + 4, 0);
    ret(ctx, 1);
}
