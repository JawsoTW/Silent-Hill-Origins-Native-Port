// 0x1C4E80 SetOption_1C4E80(obj, value): by option +0x2D8 (a jump table at 0x69E960): 0-7 hand the value to
// 0x17F758, 0x17F790, 0x17F7A0, 0x17F7B0, 0x17F7C0, 0x17F7D0, 0x17F820, 0x17F840; 8 stores it at (+0x44)+0x14C.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x1C4E80, SetOption_1C4E80, ps2x_decomp::Calls)
{
    const ps2x_decomp::Frame frame5519(ctx, 0x10u); // port 5519: the game's own stack frame, so callees see the same sp
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    const uint32_t obj = arg(ctx, 0), value = arg(ctx, 1);
    static const uint32_t kSetters[8] = {0x17F758u, 0x17F790u, 0x17F7A0u, 0x17F7B0u, 0x17F7C0u, 0x17F7D0u, 0x17F820u, 0x17F840u};
    const uint32_t option = g.ld32(obj + 0x2D8u);
    setReg(ctx, 6, obj);
    setReg(ctx, 3, option);
    setReg(ctx, 2, option < 9u ? 1u : 0x6A0000u);
    if (option >= 9u)
    {
        retVoid(ctx);
        return;
    }
    setReg(ctx, 3, (option << 2) + 0x69E960u);
    setReg(ctx, 2, 0x69E960u);
    setReg(ctx, 4, g.ld32((option << 2) + 0x69E960u));
    if (option == 8)
    {
        setReg(ctx, 2, g.ld32(obj + 0x44u));
        g.st32(g.ld32(obj + 0x44u) + 0x14Cu, value);
    }
    else
        call(rdram, ctx, runtime, kSetters[option], {value});
    retVoid(ctx);
}
