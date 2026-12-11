// 0x171CA8 SetVtableAndCall_171CA8(obj, ...): obj->+0x4 (its vtable) = 0x6957A0, then func_171CE8 (0x171CE8)
// with the same arguments (a destructor handing over to its base class); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171CA8, SetVtableAndCall_171CA8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    setReg64(ctx, 3, obj);
    setReg(ctx, 2, 0x6957A0u);
    g.st32(static_cast<uint32_t>(obj) + 4, 0x6957A0u);
    call(rdram, ctx, runtime, 0x171CE8u);
    retVoid(ctx);
}
