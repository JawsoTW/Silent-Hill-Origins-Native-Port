// 0x225C50 RwEngineTerm() (RenderWare): only when the engine is not open (open count at gp-0x7C54 is 0): closes the
// plugin registries (0x24E0E8) and the free lists (0x24CB30 FreeListModuleClose), then engine status (0x7310EC) =
// rwENGINESTATUSIDLE (0). Returns whether it did (1 / 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x225C50, RwEngineTerm, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const Guest g{rdram, ctx, runtime};
    const bool idle = g.ld32(reg(ctx, 28) - 0x7C54u) == 0;
    if (idle)
    {
        call(rdram, ctx, runtime, 0x24E0E8u);
        call(rdram, ctx, runtime, 0x24CB30u);
        g.st32(0x7310ECu, 0);
    }
    ret(ctx, idle ? 1 : 0);
}
