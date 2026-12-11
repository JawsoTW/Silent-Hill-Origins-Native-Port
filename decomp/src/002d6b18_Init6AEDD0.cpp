// 0x2D6B18 Init6AEDD0 (obj): 0x2AA1C8(obj, 0x6AEDD0); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2D6B18, Init6AEDD0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AEDD0u});
    ret(ctx, obj);
}
