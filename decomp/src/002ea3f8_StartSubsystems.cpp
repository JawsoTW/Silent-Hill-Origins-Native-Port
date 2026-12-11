// 0x2EA3F8 StartSubsystems (): starts four subsystems in order (0x2EB6B0, 0x2ECCB0, 0x2ED730, 0x2E9BB8); when one fails, shuts down the
// ones already started in reverse (0x2ED7E8, 0x2ECC70, 0x2EB670) and returns 0; returns 1 when all start
#include "decomp_d.h"

PS2X_DECOMP(0x2EA3F8, StartSubsystems, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    jal(rdram, ctx, runtime, 0x2EB6B0u);
    if (reg64(ctx, 2) == 0)
    {
        ret(ctx, 0);
        return;
    }
    int started = 1;
    jal(rdram, ctx, runtime, 0x2ECCB0u);
    if (reg64(ctx, 2) != 0)
    {
        started = 2;
        jal(rdram, ctx, runtime, 0x2ED730u);
        if (reg64(ctx, 2) != 0)
        {
            started = 3;
            jal(rdram, ctx, runtime, 0x2E9BB8u);
            if (reg64(ctx, 2) != 0)
            {
                ret(ctx, 1);
                return;
            }
        }
    }
    if (started >= 3)
        jal(rdram, ctx, runtime, 0x2ED7E8u);
    if (started >= 2)
        jal(rdram, ctx, runtime, 0x2ECC70u);
    jal(rdram, ctx, runtime, 0x2EB670u);
    ret(ctx, 0);
}
