// 0x1DE2F8 Attach24A160Twice(obj): for a non-null obj (whole register): x = 0x24A160(4, 0); if set,
// 0x25CB40(obj, 0x1DE5C8, x) and 0x25CAB8(obj, 0x1DE690, x) (callbacks). Returns x (0 for a null obj).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1DE2F8, Attach24A160Twice, ps2x_decomp::Calls)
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
        setReg(ctx, 5, 0x1DE5C8u);
        setReg64(ctx, 6, x);
        call(rdram, ctx, runtime, 0x25CB40u);
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, 0x1DE690u);
        setReg64(ctx, 6, x);
        call(rdram, ctx, runtime, 0x25CAB8u);
    }
    setReg64(ctx, 2, x);
    retVoid(ctx);
}
