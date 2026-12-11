// 0x12BFC0 SetVtables_12BFC0(obj): part of a destructor: vtables +0x7C = 0x68D198, +0x88 = 0x68D078, +0xC4 =
// 0x68D038, +0x354 = 0x68D020, +0x74 = 0x68D1B8, +0x30 = 0x68D478, then hands over to func_127D80 (0x127D80)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x12BFC0, SetVtables_12BFC0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint32_t vt[6][2] = {{0x7C, 0x68D198u}, {0x88, 0x68D078u}, {0xC4, 0x68D038u},
                               {0x354, 0x68D020u}, {0x74, 0x68D1B8u}, {0x30, 0x68D478u}};
    for (const auto &v : vt)
        g.st32(obj + v[0], v[1]);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x68D198u);
    setReg(ctx, 6, 0x68D078u);
    setReg(ctx, 7, 0x68D038u);
    setReg(ctx, 8, 0x68D020u);
    setReg(ctx, 9, 0x68D1B8u);
    setReg(ctx, 10, 0x68D478u);
    call(rdram, ctx, runtime, 0x127D80u);
    retVoid(ctx);
}
