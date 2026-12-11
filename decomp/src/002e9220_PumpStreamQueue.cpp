// 0x2E9220 PumpStreamQueue (): while the last step worked (gp-0x6F90, starting at 1): when the stream state (gp-0x726C) is 2, 0x321360(the
// semaphore at gp-0x6F88); then the entry at the read index (gp-0x7390, mod 128; 0x30 bytes each at 0x709400) goes to
// 0x2E8C50, whose result is the new gp-0x6F90, and the index moves on; returns the semaphore's address
#include "decomp_d.h"

PS2X_DECOMP(0x2E9220, PumpStreamQueue, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x50u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    g.st32(0x6BB070u - 0x6F90u, 1);
    for (;;)
    {
        if (g.ld32(0x6BB070u - 0x726Cu) == 2)
            jal(rdram, ctx, runtime, 0x321360u, {g.ld32(0x6BB070u - 0x6F88u)});
        if (g.ld32(0x6BB070u - 0x6F90u) == 0)
            break;
        const int32_t index = static_cast<int32_t>(g.ld32(0x6BB070u - 0x7390u));
        const int32_t slot = index % 128;
        const uint32_t done = jal(rdram, ctx, runtime, 0x2E8C50u, {static_cast<uint32_t>(slot) * 0x30u + 0x709400u});
        const uint32_t next = g.ld32(0x6BB070u - 0x7390u) + 1;
        g.st32(0x6BB070u - 0x6F90u, done);
        g.st32(0x6BB070u - 0x7390u, next);
        if (reg64(ctx, 2) == 0)
            break;
    }
    ret(ctx, 0x6BB070u - 0x6F88u);
}
