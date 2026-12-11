// 0x204D08 Dtor_204D08(obj, flags): destructor: the vtable (word at obj) goes back to the base one, 0x6A3CB8; obj is
// freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x204D08, Dtor_204D08, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    st32(rdram, arg(ctx, 0), 0x6A3CB8u);
    setReg(ctx, 2, 0x6A3CB8u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u);
    retVoid(ctx);
}
