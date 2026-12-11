// 0x1BE908 Dtor_69D700(obj, flags): destructor of a class whose vtable word is at +0xF8: puts back 0x69D700, and
// frees obj (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1BE908, Dtor_69D700, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    setReg(ctx, 2, 0x69D700u);
    setReg64(ctx, 5, reg64(ctx, 5) & 1u);
    st32(rdram, obj + 0xF8u, 0x69D700u);
    if (reg64(ctx, 5) != 0)
        call(rdram, ctx, runtime, 0x2022E0u, {});
    retVoid(ctx);
}
