// 0x2A9C08 DestroyViaMethod04 (obj): calls CallMethod04(obj) (0x2A9C38), then FreeAlignedBlock(obj) (0x2B4B40); returns 1
#include "decomp_d.h"

PS2X_DECOMP(0x2A9C08, DestroyViaMethod04, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2A9C38u);
    jal(rdram, ctx, runtime, 0x2B4B40u, {obj});
    ret(ctx, 1);
}
