// 0x2AD5E8 Call2B7D08Self (obj): 0x2B7D08(obj->+0); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2AD5E8, Call2B7D08Self, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2B7D08u, {g.ld32(obj)});
    ret(ctx, obj);
}
