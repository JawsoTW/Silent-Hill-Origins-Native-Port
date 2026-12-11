// 0x3155B0 MallocLock (reent): the recursive malloc lock: me = 0x321210() (thread id); when another thread holds it (owner at
// 0x687030), 0x321360(the semaphore at 0x687618) (WaitSema) and the owner becomes me; then depth (0x687034) += 1, returned
#include "decomp_d.h"

PS2X_DECOMP(0x3155B0, MallocLock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    jal(rdram, ctx, runtime, 0x321210u);
    const uint64_t me = reg64(ctx, 2);
    if (sext(g.ld32(0x687030u)) != me)
    {
        jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x687618u)});
        g.st32(0x687030u, static_cast<uint32_t>(me));
    }
    const uint32_t depth = g.ld32(0x687034u) + 1;
    g.st32(0x687034u, depth);
    ret(ctx, depth);
}
