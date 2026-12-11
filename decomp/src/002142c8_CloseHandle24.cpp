// 0x2142C8 CloseHandle24(obj): -2 for no obj, no handle at obj+0x24 or no close function at obj+0x2C. Otherwise,
// when the handle's +0x3C is set, close(word obj+0x30, it) first; then close(word obj+0x30, handle), obj+0x24 = 0,
// and 0.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x2142C8, CloseHandle24, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x20u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint32_t obj = arg(ctx, 0);
    if (obj == 0)
    {
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    const uint32_t handle = ld32(rdram, obj + 0x24u);
    setReg(ctx, 5, handle);
    if (handle == 0)
    {
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    const uint32_t closeFn = ld32(rdram, obj + 0x2Cu);
    if (closeFn == 0)
    {
        ret(ctx, 0xFFFFFFFEu);
        return;
    }
    const uint32_t inner = ld32(rdram, handle + 0x3Cu);
    setReg(ctx, 2, closeFn);
    if (inner != 0)
        call(rdram, ctx, runtime, closeFn, {ld32(rdram, obj + 0x30u), inner});
    const uint32_t closeAgain = ld32(rdram, obj + 0x2Cu);
    setReg(ctx, 2, closeAgain);
    call(rdram, ctx, runtime, closeAgain, {ld32(rdram, obj + 0x30u), ld32(rdram, obj + 0x24u)});
    st32(rdram, obj + 0x24u, 0);
    ret(ctx, 0);
}
