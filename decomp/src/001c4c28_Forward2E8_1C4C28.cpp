// 0x1C4C28 Forward2E8_1C4C28(obj): calls 0x1C4E80(obj, obj's word at +0x2E8).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4C28, Forward2E8_1C4C28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    setReg(ctx, 5, ld32(rdram, arg(ctx, 0) + 0x2E8u));
    call(rdram, ctx, runtime, 0x1C4E80u, {});
    retVoid(ctx);
}
