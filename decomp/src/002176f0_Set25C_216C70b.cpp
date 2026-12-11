// 0x2176F0 Set25C_216C70b(obj): returns 1 if obj+0x54 is 0; else +0x264 = 1, +0x260 = 2, u8 +0x25C = 0xFF, +0x268 = 8,
// +0x26C = 0 and returns 0x216C70(obj) (a2 = 8 and a3 = obj are left in the argument registers, as the game does).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2176F0, Set25C_216C70b, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj64 = reg64(ctx, 4);
    const uint32_t obj = arg(ctx, 0);
    if (g.ld32(obj + 0x54u) == 0)
        return ret(ctx, 1);
    g.st32(obj + 0x264u, 1);
    g.st32(obj + 0x260u, 2);
    g.st8(obj + 0x25Cu, 0xFF);
    g.st32(obj + 0x268u, 8);
    g.st32(obj + 0x26Cu, 0);
    setReg(ctx, 3, 0xFF);
    setReg(ctx, 6, 8);
    setReg64(ctx, 7, obj64);
    call(rdram, ctx, runtime, 0x216C70u);
    retVoid(ctx);
}
