// 0x18C918 SetVtablesAndCall_18C918(obj, ...): obj->+0x3C = 0x6991E8, obj->+0x34 = 0x699208 (its two
// vtables) and obj->+0x40 = 0, then func_13C210 (0x13C210)(obj, a1, 0x699208) (a destructor handing over to its base
// class); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18C918, SetVtablesAndCall_18C918, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 3, obj);
    setReg(ctx, 2, 0x6991E8u);
    setReg(ctx, 6, 0x699208u);
    g.st32(static_cast<uint32_t>(obj) + 0x3C, 0x6991E8u);
    g.st32(static_cast<uint32_t>(obj) + 0x34, 0x699208u);
    g.st32(static_cast<uint32_t>(obj) + 0x40, 0);
    call(rdram, ctx, runtime, 0x13C210u);
    retVoid(ctx);
}
