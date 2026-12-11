// 0x324E88 ClaimSlot72CFC0 (): after 0x324E10 (the semaphores), under the semaphore at 0x6875E8 (WaitSema 0x321360 / SignalSema
// 0x321340): the first of the 32 16-byte slots at 0x72CFC0 whose +4 is 0 gets 0x10000000 there and is returned; 0
// when all are taken
#include "decomp_d.h"

PS2X_DECOMP(0x324E88, ClaimSlot72CFC0, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const Frame frame(ctx, 0x30);
    jal(rdram, ctx, runtime, 0x324E10u);
    jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6875E8u)});
    for (uint32_t slot = 0x72CFC0u; slot < 0x72CFC0u + 0x200; slot += 0x10)
        if (g.ld32(slot + 4) == 0)
        {
            g.st32(slot + 4, 0x10000000u);
            jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u), 0x10000000u});
            ret(ctx, slot);
            return;
        }
    jal(rdram, ctx, runtime, 0x321340u, {g.ld32(0x6875E8u), 0x10000000u});
    ret(ctx, 0);
}
