// 0x21B798 ReleaseRef(obj): the count at obj+0 goes down by 1; when it reaches 0, the buffer at obj+0x30 (if any)
// is released with 0x202350 and cleared, and obj is freed (operator delete, 0x2022E0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x21B798, ReleaseRef, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    const uint32_t count = ld32(rdram, obj) - 1u;
    st32(rdram, obj, count);
    if (count != 0 || obj == 0)
    {
        ret(ctx, count);
        return;
    }
    const uint32_t buffer = ld32(rdram, obj + 0x30u);
    if (buffer != 0)
    {
        call(rdram, ctx, runtime, 0x202350u, {buffer});
        st32(rdram, obj + 0x30u, 0);
    }
    call(rdram, ctx, runtime, 0x2022E0u, {obj});
    retVoid(ctx);
}
