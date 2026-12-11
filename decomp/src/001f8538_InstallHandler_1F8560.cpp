// 0x1F8538 InstallHandler_1F8560(): the handler at 0x5BEC54 becomes 0x1F8560, which is then called straight away
// (its result is returned).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F8538, InstallHandler_1F8560, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t handler = 0x1F8560u;
    st32(rdram, 0x5BEC54u, handler);
    setReg(ctx, 2, handler);
    setReg(ctx, 3, 0x5C0000u);
    call(rdram, ctx, runtime, handler);
    retVoid(ctx);
}
