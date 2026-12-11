// 0x206FC0 Call282DB8ReturnSelf(obj, ...): 0x282DB8(obj, ...); returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x206FC0, Call282DB8ReturnSelf, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    call(rdram, ctx, runtime, 0x282DB8u);
    ret(ctx, obj);
}
