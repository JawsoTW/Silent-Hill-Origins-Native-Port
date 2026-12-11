// 0x19F038 NewKeyObject_19F038(unused, unused, x): allocates 0x40 bytes (func_2023C0 (0x2023C0)(0x40, 2)),
// InitKeyObj_5C0168_2015C8 (0x2015C8)(it), vtable +0x3C = 0x69A568, then func_19D138 (0x19D138)(x); returns it
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F038, NewKeyObject_19F038, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t x = reg64(ctx, 6);
    const uint32_t obj = call(rdram, ctx, runtime, 0x2023C0u, {0x40, 2});
    call(rdram, ctx, runtime, 0x2015C8u, {obj});
    g.st32(obj + 0x3C, 0x69A568u);
    setReg64(ctx, 4, x);
    call(rdram, ctx, runtime, 0x19D138u);
    ret(ctx, obj);
}
