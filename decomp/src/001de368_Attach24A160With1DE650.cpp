// 0x1DE368 Attach24A160With1DE650(obj): for a non-null obj (whole register): x = 0x24A160(4, 0); if x is set,
// 0x255168(obj, 0x1DE650 (a callback), x). Returns x (0 for a null obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE368, Attach24A160With1DE650, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x24A160u, {4u, 0u});
    const uint64_t x = reg64(ctx, 2);
    setReg(ctx, 5, 0x1E0000u);
    if (x != 0)
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, 0x1DE650u);
        setReg64(ctx, 6, x);
        call(rdram, ctx, runtime, 0x255168u);
    }
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
