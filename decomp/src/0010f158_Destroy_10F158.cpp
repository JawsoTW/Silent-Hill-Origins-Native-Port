// 0x10F158 Destroy_10F158(obj, flags): a destructor: obj->+4 = vtable 0x68A2D0, then with the manager at *0x3382F0
// func_10E528 (0x10E528)(manager, obj) and func_10C3A0 (0x10C3A0)(manager, obj), obj->+0 = 0, and when flags & 1
// frees obj (func_2022E0 (0x2022E0))
#include "ps2x_decomp.h"

PS2X_DECOMP(0x10F158, Destroy_10F158, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    g.st32(obj + 4, 0x68A2D0u);
    call(rdram, ctx, runtime, 0x10E528u, {g.ld32(0x3382F0u), obj});
    call(rdram, ctx, runtime, 0x10C3A0u, {g.ld32(0x3382F0u), obj});
    g.st32(obj, 0);
    if (flags & 1)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
