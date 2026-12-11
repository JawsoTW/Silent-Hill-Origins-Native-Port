// 0x315610 ReleaseRecursiveLock (): counts the word at 0x687034 down; at 0 the owner word 0x687030 becomes -1 and the semaphore at 0x687618 is
// signalled (0x321340); returns the new count (or what 0x321340 gave)
// port 5516: a callee's v0 is handed back whole (64 bits), as the game's code leaves it
#include "decomp_d.h"

PS2X_DECOMP(0x315610, ReleaseRecursiveLock, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t count = g.ld32(0x687034u) - 1;
    g.st32(0x687034u, count);
    if (count != 0)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t sema = g.ld32(0x687618u);
    g.st32(0x687030u, 0xFFFFFFFFu);
    (static_cast<void>(jal(rdram, ctx, runtime, 0x321340u, {sema})), retVoid(ctx));
}
