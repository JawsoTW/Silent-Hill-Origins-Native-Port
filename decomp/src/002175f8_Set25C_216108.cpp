// 0x2175F8 Set25C_216108(obj): u8 obj+0x25C = 0xFF, +0x260 = 2, +0x264 = 1, +0x268 = 8, +0x26C = 0, then returns
// 0x216108(obj) (t0 = 1 and t1 = 8 are left in the 5th/6th argument registers, as the game does).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2175F8, Set25C_216108, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st8(obj + 0x25Cu, 0xFF);
    g.st32(obj + 0x260u, 2);
    g.st32(obj + 0x264u, 1);
    g.st32(obj + 0x268u, 8);
    g.st32(obj + 0x26Cu, 0);
    setReg(ctx, 3, 2);
    setReg(ctx, 8, 1);
    setReg(ctx, 9, 8);
    call(rdram, ctx, runtime, 0x216108u);
    retVoid(ctx);
}
