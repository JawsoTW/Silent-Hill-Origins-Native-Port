// 0x1D8778 Update6F89DC(...): only when the word at 0x339DA0 is set (else returns 0x340000, as the game's code leaves
// v0) and there is an object at 0x6F89DC (else returns 0): r = 0x113B28(...); the word at 0x339DA4 is cleared if set;
// then 0x2250A8(object, 0, r != 0).
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1D8778, Update6F89DC, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x30u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t on = g.ld32(0x339DA0u);
    setReg(ctx, 3, on);
    if (on == 0)
    {
        ret(ctx, 0x340000u);
        return;
    }
    if (g.ld32(0x6F89DCu) == 0)
    {
        ret(ctx, 0);
        return;
    }
    call(rdram, ctx, runtime, 0x113B28u);
    setReg(ctx, 6, reg64(ctx, 2) != 0 ? 1u : 0u);
    setReg(ctx, 3, 0x340000u);
    if (g.ld32(0x339DA4u) != 0)
        g.st32(0x339DA4u, 0);
    setReg(ctx, 4, g.ld32(0x6F89DCu));
    setReg(ctx, 5, 0);
    call(rdram, ctx, runtime, 0x2250A8u);
    retVoid(ctx);
}
