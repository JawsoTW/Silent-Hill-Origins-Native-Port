// 0x1CF8E8 HookChildren6A0858(obj): returns 0 for no obj. Else the child named by 0x6A0858 (0x1B2650(obj, name)) gets
// the handler 0x1CF888 and the child named by 0x6A0870 gets 0x1CF808, each with 0x1AF228(child, 0, handler) when it
// is found. Returns 1.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1CF8E8, HookChildren6A0858, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const uint64_t obj = reg64(ctx, 4);
    if (obj == 0)
    {
        ret(ctx, 0);
        return;
    }
    static const uint32_t hooks[2][2] = {{0x6A0858u, 0x1CF888u}, {0x6A0870u, 0x1CF808u}};
    for (const auto &h : hooks)
    {
        setReg64(ctx, 4, obj);
        setReg(ctx, 5, h[0]);
        call(rdram, ctx, runtime, 0x1B2650u);
        setReg(ctx, 6, 0x1D0000u);
        const uint64_t child = reg64(ctx, 2);
        if (child != 0)
        {
            setReg64(ctx, 4, child);
            setReg(ctx, 5, 0);
            setReg(ctx, 6, h[1]);
            call(rdram, ctx, runtime, 0x1AF228u);
        }
    }
    ret(ctx, 1);
}
