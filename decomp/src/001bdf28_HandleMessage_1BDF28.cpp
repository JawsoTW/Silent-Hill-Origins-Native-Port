// 0x1BDF28 HandleMessage_1BDF28(obj, msg): messages 0x30 and 0x31 set +0x29C and +0x298 to 1 and clear +0x2A0
// (v0 = 1); anything else goes to the base handler 0x1AF418(obj, msg).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BDF28, HandleMessage_1BDF28, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t id = g.ld32(arg(ctx, 1));
    setReg(ctx, 3, id);
    if (id == 0x30u || id == 0x31u)
    {
        g.st32(obj + 0x2A0u, 0);
        g.st32(obj + 0x29Cu, 1);
        g.st32(obj + 0x298u, 1);
        ret(ctx, 1);
        return;
    }
    setReg(ctx, 2, 0x31u);
    call(rdram, ctx, runtime, 0x1AF418u, {});
    retVoid(ctx);
}
