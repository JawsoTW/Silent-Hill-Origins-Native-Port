// 0x25DE38 CallIfPlugin79FCIs(obj, x): 0x25E898(x, obj) when the word at +0x0 of obj's plugin data (obj + the offset at gp - 0x79FC) is x;
// returns obj.
#include "ps2x_decomp.h"

PS2X_DECOMP(0x25DE38, CallIfPlugin79FCIs, ps2x_decomp::Calls)
{
    using namespace ps2x_decomp;
    const Guest g{rdram, ctx, runtime};
    Frame stackFrame(ctx, 0x20); // the game's stack frame: callees see the same stack addresses
    const uint32_t obj = arg(ctx, 0);
    const uint32_t data = obj + g.ld32(reg(ctx, 28) - 0x79FCu);
    setReg64(ctx, 4, reg64(ctx, 5));
    setReg(ctx, 2, data);
    if (data != 0)
    {
        const uint32_t word = g.ld32(data + 0x0u);
        setReg(ctx, 2, word);
        if (reg64(ctx, 4) == static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(word))))
        {
            setReg(ctx, 5, obj);
            call(rdram, ctx, runtime, 0x25E898u);
        }
    }
    return ret(ctx, obj);
}
