// 0x18BD48 SetVtablesAndCall_18BD48(obj, ...): obj->+0x7C = 0x698F58, obj->+0x74 = 0x698F78, obj->+0x30 =
// 0x698FC0 (its vtables), then func_191418 (0x191418)(obj, a1, 0x698F78, 0x698FC0) (a destructor handing over to its
// base class); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x18BD48, SetVtablesAndCall_18BD48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 2, obj);
    setReg(ctx, 3, 0x698F58u);
    setReg(ctx, 6, 0x698F78u);
    setReg(ctx, 7, 0x698FC0u);
    g.st32(static_cast<uint32_t>(obj) + 0x7C, 0x698F58u);
    g.st32(static_cast<uint32_t>(obj) + 0x74, 0x698F78u);
    g.st32(static_cast<uint32_t>(obj) + 0x30, 0x698FC0u);
    call(rdram, ctx, runtime, 0x191418u);
    retVoid(ctx);
}
