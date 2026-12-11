// 0x11C0E8 SetVtablesAndCall_11C0E8(obj, ...): obj->+0x3C = 0x68B170 and obj->+0x34 = 0x68B190 (its two
// vtables), then func_111978 (0x111978) with the same arguments (a destructor handing over to its base class);
// returns
// what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x11C0E8, SetVtablesAndCall_11C0E8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x68B170u);
    setReg(ctx, 3, 0x68B190u);
    g.st32(obj + 0x3C, 0x68B170u);
    g.st32(obj + 0x34, 0x68B190u);
    call(rdram, ctx, runtime, 0x111978u);
    retVoid(ctx);
}
