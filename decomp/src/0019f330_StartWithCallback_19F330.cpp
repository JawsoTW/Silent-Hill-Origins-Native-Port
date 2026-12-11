// 0x19F330 StartWithCallback_19F330(list, value): when list is set, the word at 0x339088 = value and
// func_22AC58 (0x22AC58)(list, 0x19F138, 0); returns what that returns
#include "ps2x_decomp.h"

PS2X_DECOMP(0x19F330, StartWithCallback_19F330, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint64_t value = reg64(ctx, 5);
    setReg64(ctx, 3, value);
    if (reg64(ctx, 4) != 0)
    {
        setReg(ctx, 2, 0x340000u);
        g.st32(0x339088u, static_cast<uint32_t>(value));
        setReg(ctx, 5, 0x19F138u);
        setReg64(ctx, 6, 0);
        call(rdram, ctx, runtime, 0x22AC58u);
    }
    retVoid(ctx);
}
