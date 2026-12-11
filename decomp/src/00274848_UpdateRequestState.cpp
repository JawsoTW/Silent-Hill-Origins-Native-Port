// 0x274848 UpdateRequestState(request, wait): returns the request's state (+0x38) after bringing it up to date. A
// request in state 3 returns 3 at once unless wait is set, then waits on its semaphore (+0x60) first. In phase 5
// (+0x40) the byte count +0x44 = position +0x10 - start +0x20 (64-bit, kept as int); then, unless +0x68 is set,
// 0x275158 updates the request.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x274848, UpdateRequestState, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t request = arg(ctx, 0);
    if (g.ld32(request + 0x38u) == 3u)
    {
        if (arg(ctx, 1) == 0)
            return ret(ctx, 3);
        setReg(ctx, 4, g.ld32(request + 0x60u));
        call(rdram, ctx, runtime, 0x321360u); // WaitSema
    }
    bool update = true;
    if (g.ld32(request + 0x40u) == 5u)
    {
        const uint64_t done = g.ld64(request + 0x10u) - g.ld64(request + 0x20u);
        g.st32(request + 0x44u, static_cast<uint32_t>(done));
        update = g.ld32(request + 0x68u) == 0;
    }
    if (update)
    {
        setReg(ctx, 4, request);
        call(rdram, ctx, runtime, 0x275158u);
    }
    return ret(ctx, g.ld32(request + 0x38u));
}
