// 0x2062F8 Dtor_6A3F00(obj, flags): obj+0x28 = vtable 0x6A3F00; when obj+0x34 is set and obj+0x2C holds something,
// 0x202350(word obj+0x2C); then 0x205740(obj, flags) (the base destructor).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2062F8, Dtor_6A3F00, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0), flags = arg(ctx, 1);
    st32(rdram, obj + 0x28u, 0x6A3F00u);
    setReg(ctx, 2, 0x6A3F00u);
    if (ld32(rdram, obj + 0x34u) != 0)
    {
        const uint32_t owned = ld32(rdram, obj + 0x2Cu);
        if (owned != 0)
            call(rdram, ctx, runtime, 0x202350u, {owned});
    }
    call(rdram, ctx, runtime, 0x205740u, {obj, flags});
    retVoid(ctx);
}
