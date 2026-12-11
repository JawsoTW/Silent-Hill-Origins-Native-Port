// 0x1FF580 CreatePool14_5C0134(n, b): the word at 0x5C0134 = 0x24C338(0x14, n (0x14 when 0), 0x10, b, 0, 0x40000);
// returns it.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1FF580, CreatePool14_5C0134, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    setReg64(ctx, 7, reg64(ctx, 5));
    setReg64(ctx, 5, reg64(ctx, 4) != 0 ? reg64(ctx, 4) : 0x14u);
    setReg(ctx, 4, 0x14u);
    setReg(ctx, 6, 0x10u);
    setReg(ctx, 8, 0);
    setReg(ctx, 9, 0x40000u);
    call(rdram, ctx, runtime, 0x24C338u);
    g.st32(0x5C0134u, reg(ctx, 2));
    retVoid(ctx);
}
