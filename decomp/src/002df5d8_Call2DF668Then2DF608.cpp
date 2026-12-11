// 0x2DF5D8 Call2DF668Then2DF608 (obj): 0x2DF668(obj), then 0x2DF608(obj); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2DF5D8, Call2DF668Then2DF608, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2DF668u);
    jal(rdram, ctx, runtime, 0x2DF608u, {obj});
    ret(ctx, obj);
}
