// 0x1DAA58 Call226348IfListEmpty90(obj, ...): if the list at obj+0x90 is empty (its head points back at itself):
// 0x226348(obj, ...) and returns 1; else returns 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DAA58, Call226348IfListEmpty90, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t head = g.ld32(obj + 0x90u);
    setReg(ctx, 3, head);
    setReg(ctx, 2, 0);
    if (head != obj + 0x90u)
    {
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x226348u);
    ret(ctx, 1);
}
