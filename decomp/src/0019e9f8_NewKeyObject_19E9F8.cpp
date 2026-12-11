// 0x19E9F8 NewKeyObject_19E9F8(unused, unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), its vtable (+0x3C) = 0x69A798, and +0x18 = func_1968A8 (0x1968A8)(x);
// returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19E9F8, NewKeyObject_19E9F8, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 7);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    setReg(ctx, 3, 0x69A798u);
    setReg64(ctx, 4, x);
    g.st32(obj + 0x3C, 0x69A798u);
    g.st32(obj + 0x18, call(rdram, ctx, runtime, 0x1968A8u));
    ret(ctx, obj);
}
