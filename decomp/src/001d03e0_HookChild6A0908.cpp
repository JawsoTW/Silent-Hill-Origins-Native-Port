// 0x1D03E0 HookChild6A0908(obj): returns 0 for no obj. Else if the child named by 0x6A0908 (0x1B2650(obj, name)) is
// found it gets handlers with 0x1AF228(child, event, handler): event 8 -> 0x1CFF90, 3 -> 0x1D00D0, 0 and 2 ->
// 0x1CFED8. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D03E0, HookChild6A0908, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x40u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    if (reg64(ctx, 4) == 0)
    {
        ret(ctx, 0);
        return;
    }
    setReg(ctx, 5, 0x6A0908u);
    call(rdram, ctx, runtime, 0x1B2650u);
    const uint64_t child = reg64(ctx, 2);
    setReg(ctx, 6, 0x1D0000u);
    if (child != 0)
    {
        static const uint32_t hooks[4][2] = {{8u, 0x1CFF90u}, {3u, 0x1D00D0u}, {0u, 0x1CFED8u}, {2u, 0x1CFED8u}};
        for (const auto &h : hooks)
        {
            setReg64(ctx, 4, child);
            setReg(ctx, 5, h[0]);
            setReg(ctx, 6, h[1]);
            call(rdram, ctx, runtime, 0x1AF228u);
        }
    }
    ret(ctx, 1);
}
