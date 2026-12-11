// 0x1D0EE0 HookChildren6A0B50(obj): returns 0 for no obj. Else the child named by 0x6A0B50 (0x1B2650(obj, name)) gets
// the handler 0x1D0F78 (0x1AF228(child, 0, handler)) when found; the child named by 0x6A0B70 is kept at 0x339A34 and,
// when found, gets 0x1D0FE0 for event 3. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D0EE0, HookChildren6A0B50, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, 0x6A0B50u);
    call(rdram, ctx, runtime, 0x1B2650u);
    setReg(ctx, 6, 0x1D0000u);
    const uint64_t first = reg64(ctx, 2);
    if (first != 0)
    {
        setReg64(ctx, 4, first);
        setReg(ctx, 5, 0);
        setReg(ctx, 6, 0x1D0F78u);
        call(rdram, ctx, runtime, 0x1AF228u);
    }
    setReg64(ctx, 4, obj);
    setReg(ctx, 5, 0x6A0B70u);
    call(rdram, ctx, runtime, 0x1B2650u);
    const uint64_t second = reg64(ctx, 2);
    setReg64(ctx, 4, second);
    g.st32(0x339A34u, static_cast<uint32_t>(second));
    if (second != 0)
    {
        setReg(ctx, 5, 3);
        setReg(ctx, 6, 0x1D0FE0u);
        call(rdram, ctx, runtime, 0x1AF228u);
    }
    ret(ctx, 1);
}
