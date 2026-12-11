// 0x13FC30 SetVtables_13FC30(obj): part of a destructor: sets its vtables, +0x3C = 0x690908, +0x48 = 0x6907E8,
// +0x84 = 0x6907A8 and +0x34 = 0x690928, then hands over to func_13B858 (0x13B858)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x13FC30, SetVtables_13FC30, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x690908u);
    setReg(ctx, 6, 0x6907E8u);
    setReg(ctx, 7, 0x6907A8u);
    setReg(ctx, 8, 0x690928u);
    g.st32(obj + 0x3C, 0x690908u);
    g.st32(obj + 0x48, 0x6907E8u);
    g.st32(obj + 0x84, 0x6907A8u);
    g.st32(obj + 0x34, 0x690928u);
    call(rdram, ctx, runtime, 0x13B858u);
    retVoid(ctx);
}
