// 0x2A9038 InitWithRadius (obj, r f12): 0x2AA1C8(obj, 0x6AE468) (a table), then obj->+0x4C = r; returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2A9038, InitWithRadius, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const float radius = farg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2AA1C8u, {obj, 0x6AE468u});
    g.stf(obj + 0x4C, radius);
    ret(ctx, obj);
}
