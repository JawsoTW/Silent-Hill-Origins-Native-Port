// 0x1F6048 DestroySingleton_5BEB14(): when the object at 0x5BEB14 exists: 0x205BF8(obj+0x18), operator delete(obj)
// (0x2022E0), and the pointer is cleared.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1F6048, DestroySingleton_5BEB14, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = ld32(rdram, 0x5BEB14u);
    if (obj == 0)
    {
        setReg(ctx, 4, 0);
        retVoid(ctx);
        return;
    }
    call(rdram, ctx, runtime, 0x205BF8u, {obj + 0x18u});
    call(rdram, ctx, runtime, 0x2022E0u, {ld32(rdram, 0x5BEB14u)});
    st32(rdram, 0x5BEB14u, 0);
    retVoid(ctx);
}
