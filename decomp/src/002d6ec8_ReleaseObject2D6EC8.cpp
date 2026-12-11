// 0x2D6EC8 ReleaseObject2D6EC8 (obj): ClearChainAndFree(obj) (0x2ABB88), then DestroyUnlessField50(obj->+4) (0x2D7000); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2D6EC8, ReleaseObject2D6EC8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2ABB88u);
    jal(rdram, ctx, runtime, 0x2D7000u, {g.ld32(obj + 4)});
    ret(ctx, 1);
}
