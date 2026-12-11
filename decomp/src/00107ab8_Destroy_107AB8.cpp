// 0x107AB8 Destroy_107AB8(obj, flags): a destructor: vtable +0x38 = 0x689BB0; when obj->+0x30 is set,
// func_1ED508 (0x1ED508)(it, 3); when flags bit 0 is set, frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x107AB8, Destroy_107AB8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0);
    const uint64_t flags = reg64(ctx, 5);
    g.st32(obj + 0x38, 0x689BB0u);
    if (g.ld32(obj + 0x30) != 0)
        call(rdram, ctx, runtime, 0x1ED508u, {g.ld32(obj + 0x30), 3});
    setReg(ctx, 2, static_cast<uint32_t>(flags & 1));
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
