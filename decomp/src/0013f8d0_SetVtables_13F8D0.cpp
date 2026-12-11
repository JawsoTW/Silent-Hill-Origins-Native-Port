// 0x13F8D0 SetVtables_13F8D0(obj): part of a destructor: sets its vtables, +0x3C = 0x690460, +0x48 = 0x690340,
// +0x84 = 0x690480 and +0x34 = 0x6904C0, then hands over to func_100340 (0x100340)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13F8D0, SetVtables_13F8D0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x690460u);
    setReg(ctx, 6, 0x690340u);
    setReg(ctx, 7, 0x690480u);
    setReg(ctx, 8, 0x6904C0u);
    g.st32(obj + 0x3C, 0x690460u);
    g.st32(obj + 0x48, 0x690340u);
    g.st32(obj + 0x84, 0x690480u);
    g.st32(obj + 0x34, 0x6904C0u);
    call(rdram, ctx, runtime, 0x100340u);
    retVoid(ctx);
}
