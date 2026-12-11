// 0x2EBCD8 Apply2EAD20ReturnSelf (obj, unused, value): calls 0x2EAD20(obj, value, value); returns obj
#include "decomp_d.h"

PS2X_DECOMP(0x2EBCD8, Apply2EAD20ReturnSelf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    using namespace ps2x_decomp_d;
    const uint32_t obj = arg(ctx, 0);
    jal(rdram, ctx, runtime, 0x2EAD20u, {obj, arg(ctx, 2)});
    ret(ctx, obj);
}
