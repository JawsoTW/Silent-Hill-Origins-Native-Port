// 0x25D710 UnhookSectorRender(obj): 0x25D400(obj), then puts back the callback that 0x25D6D0 saved in obj's plugin
// data (+4 of obj + the offset at gp - 0x7A04) at +0x10; returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25D710, UnhookSectorRender, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x30); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x7A04u);
    call(rdram, ctx, runtime, 0x25D400u);
    const uint32_t callback = g.ld32(data + 4u);
    g.st32(obj + 0x10u, callback);
    setReg(ctx, 3, callback);
    return ret(ctx, obj);
}
