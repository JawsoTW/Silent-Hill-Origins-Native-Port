// 0x1479C0 SetVtables_1479C0(obj): part of a destructor: sets its vtables, +0x3C = 0x6912A0, +0x48 = 0x691180,
// +0x84 = 0x691140 and +0x34 = 0x6912C0, then hands over to func_13B858 (0x13B858)(obj)
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1479C0, SetVtables_1479C0, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, obj);
    setReg(ctx, 3, 0x6912A0u);
    setReg(ctx, 6, 0x691180u);
    setReg(ctx, 7, 0x691140u);
    setReg(ctx, 8, 0x6912C0u);
    g.st32(obj + 0x3C, 0x6912A0u);
    g.st32(obj + 0x48, 0x691180u);
    g.st32(obj + 0x84, 0x691140u);
    g.st32(obj + 0x34, 0x6912C0u);
    call(rdram, ctx, runtime, 0x13B858u);
    retVoid(ctx);
}
