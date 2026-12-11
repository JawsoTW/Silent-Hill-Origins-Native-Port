// 0x299B28 IosCloseStreambuf(ios): closes the streambuf at +0 (0x29F438 when its flag 0x2000 is set, else its
// virtual close in the vtable slot at +0x58: this delta at +0x58, function at +0x5C), then +0 = NULL and the state
// byte +0x1A = 4.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x299B28, IosCloseStreambuf, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t ios = arg(ctx, 0);
    const uint32_t sb = g.ld32(ios);
    setReg(ctx, 5, sb);
    if (g.ld32(sb) & 0x2000u)
        call(rdram, ctx, runtime, 0x29F438u, {sb});
    else
    {
        const uint32_t vtable = g.ld32(sb + 0x50u);
        const int32_t delta = static_cast<int16_t>(g.ld16(vtable + 0x58u));
        const uint32_t fn = g.ld32(vtable + 0x5Cu);
        setReg(ctx, 3, vtable);
        setReg(ctx, 2, fn);
        setReg(ctx, 4, sb + static_cast<uint32_t>(delta));
        call(rdram, ctx, runtime, fn);
    }
    g.st32(ios, 0);
    g.st8(ios + 0x1Au, 4);
    return ret(ctx, 4);
}
