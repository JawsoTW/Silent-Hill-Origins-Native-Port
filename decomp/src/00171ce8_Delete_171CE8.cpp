// 0x171CE8 Delete_171CE8(obj, flags): a destructor: sets the vtable at +0x4 to 0x695830; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x171CE8, Delete_171CE8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x4, 0x695830u);
    setReg(ctx, 2, 0x695830u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
