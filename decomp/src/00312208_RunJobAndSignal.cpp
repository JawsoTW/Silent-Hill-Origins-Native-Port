// 0x312208 RunJobAndSignal (job): r = job->fn (+4)(job->arg (+8)); r == 0: 0x321160(0); else 0x321340(r->+0) (SignalSema) when the
// state word at gp-0x726C is 2, then 0x321240()
#include "decomp_d.h"

PS2X_DECOMP(0x312208, RunJobAndSignal, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t job = arg(ctx, 0);
    const uint32_t r = jal(rdram, ctx, runtime, g.ld32(job + 4), {g.ld32(job + 8)});
    const uint64_t r64 = reg64(ctx, 2);
    if (r64 == 0)
    {
        jal(rdram, ctx, runtime, 0x321160u, {0u});
        retVoid(ctx);
        return;
    }
    if (g.ld32(reg(ctx, 28) - 0x726C) == 2)
        jal(rdram, ctx, runtime, 0x321340u, {g.ld32(r)});
    else
        setReg64(ctx, 4, r64);
    jal(rdram, ctx, runtime, 0x321240u);
    retVoid(ctx);
}
