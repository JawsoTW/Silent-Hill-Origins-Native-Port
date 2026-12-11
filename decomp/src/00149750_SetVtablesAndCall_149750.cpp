// 0x149750 SetVtablesAndCall_149750(obj, ...): obj->+0x3C = 0x6918F0 and obj->+0x34 = 0x6918A0 (its two
// vtables), then func_13C210 (0x13C210) with the same arguments (a destructor handing over to its base class);
// returns
// what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x149750, SetVtablesAndCall_149750, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x6918F0u);
    setReg(ctx, 3, 0x6918A0u);
    g.st32(obj + 0x3C, 0x6918F0u);
    g.st32(obj + 0x34, 0x6918A0u);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
