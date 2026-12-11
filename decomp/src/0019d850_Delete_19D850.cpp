// 0x19D850 Delete_19D850(obj, flags): a destructor: sets the vtable at +0x10 to 0x69AC60; when flags bit 0
// is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19D850, Delete_19D850, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t flags = reg64(ctx, 5);
    g.st32(arg(ctx, 0) + 0x10, 0x69AC60u);
    setReg(ctx, 2, 0x69AC60u);
    setReg(ctx, 5, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
