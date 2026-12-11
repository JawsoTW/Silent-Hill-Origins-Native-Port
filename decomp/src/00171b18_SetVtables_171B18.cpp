// 0x171B18 SetVtables_171B18(obj, ...): part of a destructor: vtables +0x3C = 0x6956E0 and +0x34 = 0x695700,
// then hands over to func_170B40 (0x170B40) with the same arguments
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171B18, SetVtables_171B18, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    g.st32(obj + 0x3C, 0x6956E0u);
    g.st32(obj + 0x34, 0x695700u);
    setReg(ctx, 2, 0x6956E0u);
    setReg(ctx, 3, 0x695700u);
    call(rdram, ctx, runtime, 0x170B40u);
    retVoid(ctx);
}
