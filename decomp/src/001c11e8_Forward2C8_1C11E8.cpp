// 0x1C11E8 Forward2C8_1C11E8(obj, a1): calls 0x1BF158(obj, a1, obj's word at +0x2C8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C11E8, Forward2C8_1C11E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 6, ld32(rdram, arg(ctx, 0) + 0x2C8u));
    call(rdram, ctx, runtime, 0x1BF158u, {});
    retVoid(ctx);
}
