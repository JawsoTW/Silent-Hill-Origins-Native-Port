// 0x2046B0 Dtor_6A3C48(obj, flags): destructor: vtable (word at obj) = 0x6A3C48, ReleaseBuffersAndChild(obj)
// (0x204780), then the base vtable 0x6A3CB8; obj is freed (operator delete, 0x2022E0) when bit 0 of flags is set.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2046B0, Dtor_6A3C48, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const bool freeIt = (arg(ctx, 1) & 1u) != 0;
    st32(rdram, obj, 0x6A3C48u);
    call(rdram, ctx, runtime, 0x204780u, {obj});
    st32(rdram, obj, 0x6A3CB8u);
    setReg(ctx, 2, 0x6A3CB8u);
    if (freeIt)
        call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
